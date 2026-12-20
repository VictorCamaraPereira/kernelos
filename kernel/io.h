#ifndef KERNELOS_IO_H
#define KERNELOS_IO_H

/* Leitura/escrita nas portas de E/S do PC (teclado, serial, VGA...).
 * Nao existe biblioteca aqui: e instrucao direto no processador. */

static inline unsigned char inb(unsigned short port)
{
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outb(unsigned short port, unsigned char value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline void io_wait(void)
{
    outb(0x80, 0); /* porta morta: so pra dar um respiro pro hardware */
}

#endif
