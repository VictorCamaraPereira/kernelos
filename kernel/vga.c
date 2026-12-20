#include "vga.h"
#include "io.h"
#include "string.h"

#define VGA_LARGURA 80
#define VGA_ALTURA  25

static volatile unsigned short *const vga_mem =
    (volatile unsigned short *)0xB8000;

static int linha, coluna;
static unsigned char cor_atual;

static unsigned short celula(char c)
{
    return (unsigned short)c | ((unsigned short)cor_atual << 8);
}

static void mover_cursor(void)
{
    unsigned short pos = (unsigned short)(linha * VGA_LARGURA + coluna);
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

static void rolar_tela(void)
{
    /* Sobe tudo uma linha e limpa a ultima. */
    for (int y = 1; y < VGA_ALTURA; y++)
        for (int x = 0; x < VGA_LARGURA; x++)
            vga_mem[(y - 1) * VGA_LARGURA + x] = vga_mem[y * VGA_LARGURA + x];
    for (int x = 0; x < VGA_LARGURA; x++)
        vga_mem[(VGA_ALTURA - 1) * VGA_LARGURA + x] = celula(' ');
    linha = VGA_ALTURA - 1;
}

void vga_set_cor(unsigned char letra, unsigned char fundo)
{
    cor_atual = (unsigned char)((fundo << 4) | (letra & 0x0F));
}

void vga_limpar(void)
{
    for (int i = 0; i < VGA_LARGURA * VGA_ALTURA; i++)
        vga_mem[i] = celula(' ');
    linha = 0;
    coluna = 0;
    mover_cursor();
}

void vga_init(void)
{
    vga_set_cor(VGA_CINZA_CLARO, VGA_PRETO);
    vga_limpar();
}

void vga_putchar(char c)
{
    if (c == '\n') {
        coluna = 0;
        linha++;
    } else if (c == '\r') {
        coluna = 0;
    } else if (c == '\b') {
        if (coluna > 0) {
            coluna--;
            vga_mem[linha * VGA_LARGURA + coluna] = celula(' ');
        }
    } else if (c == '\t') {
        coluna = (coluna + 8) & ~7;
        if (coluna >= VGA_LARGURA) {
            coluna = 0;
            linha++;
        }
    } else {
        vga_mem[linha * VGA_LARGURA + coluna] = celula(c);
        coluna++;
        if (coluna >= VGA_LARGURA) {
            coluna = 0;
            linha++;
        }
    }
    if (linha >= VGA_ALTURA)
        rolar_tela();
    mover_cursor();
}

void vga_print(const char *s)
{
    while (*s)
        vga_putchar(*s++);
}

void vga_print_num(int value)
{
    char buf[16];
    itoa(value, buf, 10);
    vga_print(buf);
}

void vga_print_hex(unsigned int value)
{
    char buf[16];
    vga_print("0x");
    utoa(value, buf, 16);
    vga_print(buf);
}
