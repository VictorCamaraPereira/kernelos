#include "console.h"
#include "vga.h"
#include "serial.h"
#include "string.h"

void console_init(void)
{
    serial_init();
    vga_init();
}

void console_limpar(void)
{
    vga_limpar();
    serial_print("\033[2J\033[H"); /* limpa o terminal do outro lado tambem */
}

void console_set_cor(unsigned char letra, unsigned char fundo)
{
    vga_set_cor(letra, fundo);
}

void kputchar(char c)
{
    vga_putchar(c);
    if (c == '\n')
        serial_putchar('\r');
    serial_putchar(c);
}

void kprint(const char *s)
{
    while (*s)
        kputchar(*s++);
}

void kprint_num(int value)
{
    char buf[16];
    itoa(value, buf, 10);
    kprint(buf);
}

void kprint_hex(unsigned int value)
{
    char buf[16];
    kprint("0x");
    utoa(value, buf, 16);
    kprint(buf);
}
