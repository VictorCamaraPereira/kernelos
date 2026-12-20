#include "memory.h"
#include "string.h"

/* ---------- Paging (identidade, primeiros 16 MiB) ---------- */

#define PAGINA_TAMANHO 4096
#define PAGINAS_POR_TABELA 1024
#define TABELAS 4 /* 4 tabelas x 1024 paginas x 4 KiB = 16 MiB */

static unsigned int diretorio[1024] __attribute__((aligned(4096)));
static unsigned int tabelas[TABELAS][1024] __attribute__((aligned(4096)));
static int paging_ativo;

void paging_init(void)
{
    for (int i = 0; i < 1024; i++)
        diretorio[i] = 0x2; /* nao presente, leitura/escrita */

    for (int t = 0; t < TABELAS; t++) {
        for (int p = 0; p < PAGINAS_POR_TABELA; p++) {
            unsigned int fisico = (unsigned int)(t * PAGINAS_POR_TABELA + p)
                                  * PAGINA_TAMANHO;
            tabelas[t][p] = fisico | 0x3; /* presente + leitura/escrita */
        }
        diretorio[t] = (unsigned int)tabelas[t] | 0x3;
    }

    /* CR3 aponta pro diretorio; CR0 bit 31 (PG) liga o paging.
     * O #ifdef existe so pro teste no PC normal compilar este arquivo:
     * la fora nao da pra mexer em CR0/CR3 (e nem precisa). */
#ifdef __i386__
    __asm__ volatile (
        "mov %0, %%cr3\n"
        "mov %%cr0, %%eax\n"
        "or $0x80000000, %%eax\n"
        "mov %%eax, %%cr0\n"
        : : "r"(diretorio) : "eax", "memory");
#endif
    paging_ativo = 1;
}

int paging_ligado(void)
{
    return paging_ativo;
}

/* ---------- Alocador (free-list com divisao e juncao) ---------- */

struct bloco {
    unsigned int tamanho; /* tamanho util, sem contar este cabecalho */
    int livre;
    struct bloco *proximo;
};

#define CABECALHO sizeof(struct bloco)
#define ALINHAR(n) (((n) + 7u) & ~7u)

static struct bloco *primeiro;
static unsigned int heap_tamanho_total;

void heap_init(void *inicio, unsigned int tamanho)
{
    primeiro = (struct bloco *)inicio;
    primeiro->tamanho = tamanho - CABECALHO;
    primeiro->livre = 1;
    primeiro->proximo = 0;
    heap_tamanho_total = tamanho;
}

void *kmalloc(unsigned int tamanho)
{
    if (tamanho == 0)
        return 0;
    tamanho = ALINHAR(tamanho);

    for (struct bloco *b = primeiro; b; b = b->proximo) {
        if (!b->livre || b->tamanho < tamanho)
            continue;
        /* Se sobrar espaco pra outro bloco, corta em dois. */
        if (b->tamanho >= tamanho + CABECALHO + 8) {
            struct bloco *resto = (struct bloco *)
                ((unsigned char *)b + CABECALHO + tamanho);
            resto->tamanho = b->tamanho - tamanho - CABECALHO;
            resto->livre = 1;
            resto->proximo = b->proximo;
            b->proximo = resto;
            b->tamanho = tamanho;
        }
        b->livre = 0;
        return (unsigned char *)b + CABECALHO;
    }
    return 0; /* sem memoria */
}

void kfree(void *ptr)
{
    if (!ptr)
        return;
    struct bloco *b = (struct bloco *)((unsigned char *)ptr - CABECALHO);
    b->livre = 1;
    /* Junta com o vizinho da frente se ele tambem estiver livre. */
    if (b->proximo && b->proximo->livre) {
        b->tamanho += CABECALHO + b->proximo->tamanho;
        b->proximo = b->proximo->proximo;
    }
    /* E com o de tras (precisa andar a lista pra achar quem aponta pra b). */
    for (struct bloco *a = primeiro; a; a = a->proximo) {
        if (a->proximo == b && a->livre) {
            a->tamanho += CABECALHO + b->tamanho;
            a->proximo = b->proximo;
            break;
        }
    }
}

unsigned int heap_total(void)
{
    return heap_tamanho_total;
}

unsigned int heap_usado(void)
{
    unsigned int usado = 0;
    for (struct bloco *b = primeiro; b; b = b->proximo)
        if (!b->livre)
            usado += b->tamanho + CABECALHO;
    return usado;
}

unsigned int heap_livre(void)
{
    return heap_tamanho_total - heap_usado();
}

int heap_autoteste(void)
{
    /* Aloca tres blocos, escreve padroes, confere, libera o do meio,
     * aloca de novo (tem que reaproveitar) e libera tudo. */
    unsigned char *a = (unsigned char *)kmalloc(128);
    unsigned char *b = (unsigned char *)kmalloc(256);
    unsigned char *c = (unsigned char *)kmalloc(64);
    if (!a || !b || !c)
        return 0;
    memset(a, 0xAA, 128);
    memset(b, 0xBB, 256);
    memset(c, 0xCC, 64);
    for (int i = 0; i < 128; i++) if (a[i] != 0xAA) return 0;
    for (int i = 0; i < 256; i++) if (b[i] != 0xBB) return 0;
    for (int i = 0; i < 64; i++)  if (c[i] != 0xCC) return 0;

    kfree(b);
    unsigned char *d = (unsigned char *)kmalloc(200);
    if (!d)
        return 0;
    memset(d, 0xDD, 200);
    for (int i = 0; i < 128; i++) if (a[i] != 0xAA) return 0; /* vizinhos intactos */
    for (int i = 0; i < 64; i++)  if (c[i] != 0xCC) return 0;

    kfree(a);
    kfree(d);
    kfree(c);
    /* Depois de liberar tudo, tem que voltar a ser um blocao so. */
    return heap_usado() == 0 && primeiro->proximo == 0;
}
