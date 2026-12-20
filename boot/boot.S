/* KernelOS - ponto de entrada (Assembly x86, Multiboot 1)
 *
 * Quem carrega a gente e o GRUB (ou o QEMU com -kernel). Ele le o
 * cabecalho Multiboot abaixo, coloca o kernel na memoria a partir de
 * 1 MiB, entra em modo protegido 32 bits e pula para _start com:
 *   EAX = 0x2BADB002 (numero magico: "vim pelo Multiboot")
 *   EBX = endereco da estrutura com info da maquina (memoria, etc.)
 * A partir dai e com a gente: montar a pilha e chamar o C.
 */

.set MB_MAGIC,    0x1BADB002          /* assinatura que o GRUB procura */
.set MB_FLAGS,    0x00000003          /* bit0: alinhar modulos, bit1: quero info de memoria */
.set MB_CHECKSUM, -(MB_MAGIC + MB_FLAGS)

/* O cabecalho tem que estar nos primeiros 8 KiB do arquivo, alinhado em 4. */
.section .multiboot
.align 4
.long MB_MAGIC
.long MB_FLAGS
.long MB_CHECKSUM

.section .bss
.align 16
stack_bottom:
.skip 16384                            /* pilha de 16 KiB */
stack_top:

.section .text
.global _start
.type _start, @function
_start:
    mov $stack_top, %esp               /* nossa pilha (cresce pra baixo) */

    push %ebx                          /* 2o argumento: info do Multiboot */
    push %eax                          /* 1o argumento: numero magico    */
    call kernel_main

    /* Se o kernel_main voltar, nao tem pra onde ir: trava a CPU. */
    cli
1:  hlt
    jmp 1b

.section .note.GNU-stack,"",@progbits
