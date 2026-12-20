#include "serial.h"
#include "io.h"

#define COM1 0x3F8

void serial_init(void)
{
    outb(COM1 + 1, 0x00); /* sem interrupcoes, a gente pergunta (polling) */
    outb(COM1 + 3, 0x80); /* liga DLAB pra configurar a velocidade */
    outb(COM1 + 0, 0x01); /* divisor 1 = 115200 bps (parte baixa) */
    outb(COM1 + 1, 0x00); /* parte alta */
    outb(COM1 + 3, 0x03); /* 8 bits, sem paridade, 1 stop bit */
    outb(COM1 + 2, 0xC7); /* FIFO ligado e limpo */
    outb(COM1 + 4, 0x0B); /* DTR + RTS + OUT2 */
}

void serial_putchar(char c)
{
    while ((inb(COM1 + 5) & 0x20) == 0)
        ; /* espera o buffer de saida esvaziar */
    outb(COM1, (unsigned char)c);
}

void serial_print(const char *s)
{
    while (*s)
        serial_putchar(*s++);
}

int serial_tem_tecla(void)
{
    return inb(COM1 + 5) & 0x01;
}

char serial_ler(void)
{
    while (!serial_tem_tecla())
        ;
    return (char)inb(COM1);
}
