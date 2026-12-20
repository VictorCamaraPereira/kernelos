/* KernelOS - entrada principal em C.
 * O boot.S monta a pilha e chama kernel_main com o que o GRUB/QEMU
 * entregou: numero magico + estrutura Multiboot. */

#include "console.h"
#include "memory.h"
#include "vga.h"

void shell_run(void);
void shell_set_memoria_total(unsigned int kb);

extern unsigned int kernel_end; /* definido no linker.ld */

struct multiboot_info {
    unsigned int flags;
    unsigned int mem_lower; /* KiB abaixo de 1 MiB */
    unsigned int mem_upper; /* KiB acima de 1 MiB  */
};

#define HEAP_TAMANHO (4u * 1024u * 1024u) /* heap de 4 MiB */

static unsigned int alinhar_pagina(unsigned int addr)
{
    return (addr + 0xFFFu) & ~0xFFFu;
}

void kernel_main(unsigned int magic, struct multiboot_info *mbi)
{
    console_init();

    console_set_cor(VGA_VERDE_CLARO, VGA_PRETO);
    kprint("KernelOS 0.1\n");
    console_set_cor(VGA_CINZA_CLARO, VGA_PRETO);
    kprint("Kernel educacional x86: bootloader Multiboot + C, sem libc.\n\n");

    if (magic != 0x2BADB002u) {
        kprint("Aviso: numero magico Multiboot inesperado: ");
        kprint_hex(magic);
        kprint("\n");
    }

    unsigned int total_kb = 0;
    if (mbi && (mbi->flags & 0x1)) {
        total_kb = mbi->mem_lower + mbi->mem_upper;
        kprint("Memoria detectada: ");
        kprint_num((int)(total_kb / 1024));
        kprint(" MiB\n");
    }
    shell_set_memoria_total(total_kb);

    /* Heap comeca logo depois do kernel, alinhado em pagina.
     * Kernel mora em 1 MiB e e pequeno, entao o heap fica bem
     * dentro dos 16 MiB mapeados pelo paging. */
    unsigned int heap_inicio = alinhar_pagina((unsigned int)&kernel_end);
    heap_init((void *)heap_inicio, HEAP_TAMANHO);
    kprint("Heap: ");
    kprint_hex(heap_inicio);
    kprint(" (4 MiB)\n");

    paging_init();
    kprint("Paging ligado (identidade, primeiros 16 MiB).\n");

    kprint("Autoteste do alocador: ");
    kprint(heap_autoteste() ? "PASSOU\n" : "FALHOU\n");

    kprint("\nDigite 'ajuda' pra ver os comandos.\n\n");
    shell_run();
}
