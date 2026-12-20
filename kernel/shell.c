#include "shell.h"
#include "console.h"
#include "keyboard.h"
#include "serial.h"
#include "memory.h"
#include "string.h"
#include "io.h"
#include "vga.h"

#define LINHA_MAX 128

static unsigned int memoria_total_kb; /* preenchido pelo kernel_main */

void shell_set_memoria_total(unsigned int kb)
{
    memoria_total_kb = kb;
}

/* ---------- leitura de linha (teclado ou serial) ---------- */

static char ler_tecla(void)
{
    for (;;) {
        if (teclado_tem_tecla()) {
            char c = teclado_ler_char();
            if (c)
                return c;
        }
        if (serial_tem_tecla()) {
            char c = serial_ler();
            if (c == '\r')
                c = '\n';
            if (c == 127) /* DEL do terminal vira backspace */
                c = '\b';
            return c;
        }
    }
}

static int ler_linha(char *buf, int max)
{
    int n = 0;
    for (;;) {
        char c = ler_tecla();
        if (c == '\n') {
            kputchar('\n');
            buf[n] = '\0';
            return n;
        }
        if (c == '\b') {
            if (n > 0) {
                n--;
                kprint("\b \b");
            }
            continue;
        }
        if (c >= 32 && c < 127 && n < max - 1) {
            buf[n++] = c;
            kputchar(c); /* eco: mostra o que foi digitado */
        }
    }
}

/* ---------- comandos ---------- */

static void cmd_ajuda(void)
{
    kprint("Comandos do KernelOS:\n");
    kprint("  ajuda          mostra esta lista\n");
    kprint("  echo <texto>   repete o texto\n");
    kprint("  limpar         limpa a tela\n");
    kprint("  mem            mostra o uso da memoria\n");
    kprint("  memtest        testa o alocador (kmalloc/kfree)\n");
    kprint("  cpu            mostra o fabricante do processador\n");
    kprint("  cor <0-15>     muda a cor do texto\n");
    kprint("  versao         versao do sistema\n");
    kprint("  reboot         reinicia a maquina\n");
    kprint("  desligar       para o processador (halt)\n");
}

static void cmd_mem(void)
{
    kprint("Memoria total (Multiboot): ");
    if (memoria_total_kb)
        kprint_num((int)(memoria_total_kb / 1024));
    else
        kprint("?");
    kprint(" MiB\n");
    kprint("Paging: ");
    kprint(paging_ligado() ? "ligado (identidade, 16 MiB)\n" : "desligado\n");
    kprint("Heap: total ");
    kprint_num((int)(heap_total() / 1024));
    kprint(" KiB, usado ");
    kprint_num((int)heap_usado());
    kprint(" bytes, livre ");
    kprint_num((int)(heap_livre() / 1024));
    kprint(" KiB\n");
}

static void cmd_cpu(void)
{
    /* CPUID folha 0 devolve o fabricante em EBX, EDX, ECX (nessa ordem). */
    unsigned int ebx, ecx, edx;
    __asm__ volatile ("cpuid"
                      : "=b"(ebx), "=c"(ecx), "=d"(edx)
                      : "a"(0));
    char nome[13];
    memcpy(nome, &ebx, 4);
    memcpy(nome + 4, &edx, 4);
    memcpy(nome + 8, &ecx, 4);
    nome[12] = '\0';
    kprint("Processador: ");
    kprint(nome);
    kprint("\n");
}

static void executar(char *linha)
{
    /* Separa comando e argumento no primeiro espaco. */
    char *arg = linha;
    while (*arg && *arg != ' ')
        arg++;
    if (*arg) {
        *arg = '\0';
        arg++;
        while (*arg == ' ')
            arg++;
    }

    if (linha[0] == '\0') {
        return;
    } else if (strcmp(linha, "ajuda") == 0 || strcmp(linha, "help") == 0) {
        cmd_ajuda();
    } else if (strcmp(linha, "echo") == 0) {
        kprint(arg);
        kprint("\n");
    } else if (strcmp(linha, "limpar") == 0 || strcmp(linha, "clear") == 0) {
        console_limpar();
    } else if (strcmp(linha, "mem") == 0) {
        cmd_mem();
    } else if (strcmp(linha, "memtest") == 0) {
        kprint(heap_autoteste() ? "memtest: PASSOU\n" : "memtest: FALHOU\n");
    } else if (strcmp(linha, "cpu") == 0) {
        cmd_cpu();
    } else if (strcmp(linha, "cor") == 0) {
        int cor = 0, ok = arg[0] != '\0';
        for (int i = 0; arg[i]; i++) {
            if (arg[i] < '0' || arg[i] > '9') { ok = 0; break; }
            cor = cor * 10 + (arg[i] - '0');
        }
        if (ok && cor >= 0 && cor <= 15) {
            console_set_cor((unsigned char)cor, VGA_PRETO);
            kprint("Cor trocada.\n");
        } else {
            kprint("Uso: cor <0-15>\n");
        }
    } else if (strcmp(linha, "versao") == 0) {
        kprint("KernelOS 0.1 - kernel educacional x86 (Assembly + C)\n");
    } else if (strcmp(linha, "reboot") == 0) {
        kprint("Reiniciando...\n");
        /* Pulso de reset pelo controlador do teclado (porta 0x64). */
        while (inb(0x64) & 0x02)
            ;
        outb(0x64, 0xFE);
        for (;;) __asm__ volatile ("hlt");
    } else if (strcmp(linha, "desligar") == 0 || strcmp(linha, "halt") == 0) {
        kprint("Processador parado. Pode fechar o emulador.\n");
        __asm__ volatile ("cli");
        for (;;) __asm__ volatile ("hlt");
    } else {
        kprint("Comando nao conhecido: ");
        kprint(linha);
        kprint("\nDigite 'ajuda' pra ver os comandos.\n");
    }
}

void shell_run(void)
{
    char linha[LINHA_MAX];
    for (;;) {
        console_set_cor(VGA_VERDE_CLARO, VGA_PRETO);
        kprint("kernelos> ");
        console_set_cor(VGA_CINZA_CLARO, VGA_PRETO);
        ler_linha(linha, LINHA_MAX);
        executar(linha);
    }
}
