/* Teste do alocador e das funcoes de texto rodando no PC normal,
 * sem emulador. Compila com: make test-host
 * (memory.c e string.c nao dependem de hardware, so o paging usa
 * instrucao privilegiada - e ele nao e chamado aqui.) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../kernel/memory.h"
#include "../kernel/string.h"

static int falhas;

#define CONFERE(cond, nome) do { \
    if (cond) { printf("  ok   %s\n", nome); } \
    else { printf("  FALHA %s\n", nome); falhas++; } \
} while (0)

int main(void)
{
    printf("KernelOS - teste no host\n");

    /* texto */
    char buf[32];
    CONFERE(strlen("kernel") == 6, "strlen");
    CONFERE(strcmp("abc", "abc") == 0 && strcmp("abc", "abd") < 0, "strcmp");
    itoa(-42, buf, 10);
    CONFERE(strcmp(buf, "-42") == 0, "itoa negativo");
    utoa(0xB8000, buf, 16);
    CONFERE(strcmp(buf, "b8000") == 0, "utoa hex");

    /* alocador sobre um buffer comum */
    static unsigned char arena[64 * 1024];
    heap_init(arena, sizeof(arena));
    CONFERE(heap_total() == sizeof(arena), "heap_total");
    CONFERE(heap_autoteste() == 1, "heap_autoteste");
    CONFERE(heap_usado() == 0, "heap vazio depois do autoteste");

    unsigned char *a = kmalloc(1000);
    unsigned char *b = kmalloc(2000);
    CONFERE(a && b && a != b, "duas alocacoes distintas");
    memset(a, 0x5A, 1000);
    memset(b, 0xA5, 2000);
    int intacto = 1;
    for (int i = 0; i < 1000; i++) if (a[i] != 0x5A) intacto = 0;
    for (int i = 0; i < 2000; i++) if (b[i] != 0xA5) intacto = 0;
    CONFERE(intacto, "conteudo nao se mistura");

    kfree(a);
    unsigned char *c = kmalloc(500);
    CONFERE(c == a, "reaproveita bloco liberado");
    kfree(c);
    kfree(b);
    CONFERE(heap_usado() == 0, "tudo liberado no fim");

    CONFERE(kmalloc(0) == NULL, "kmalloc(0) = NULL");
    CONFERE(kmalloc(1024 * 1024) == NULL, "pedido maior que o heap = NULL");

    printf(falhas ? "RESULTADO: %d falha(s)\n" : "RESULTADO: tudo passou\n",
           falhas);
    return falhas ? 1 : 0;
}
