/* KernelOS - script do linker
 * O kernel mora a partir de 1 MiB (0x100000): abaixo disso fica a
 * memoria de video, a BIOS e outras coisas antigas do PC.
 */
ENTRY(_start)

SECTIONS
{
    . = 1M;

    .text BLOCK(4K) : ALIGN(4K)
    {
        *(.multiboot)   /* cabecalho Multiboot primeiro, senao o GRUB nao acha */
        *(.text)
    }

    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata)
    }

    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data)
    }

    .bss BLOCK(4K) : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }

    /* Fim do kernel na memoria: o alocador comeca depois daqui. */
    kernel_end = .;
}
