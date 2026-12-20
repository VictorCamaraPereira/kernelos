#ifndef KERNELOS_VGA_H
#define KERNELOS_VGA_H

/* Tela de texto VGA: 80 colunas x 25 linhas, memoria em 0xB8000.
 * Cada celula sao 2 bytes: o caractere e a cor (fundo << 4 | letra). */

enum vga_color {
    VGA_PRETO = 0, VGA_AZUL, VGA_VERDE, VGA_CIANO,
    VGA_VERMELHO, VGA_MAGENTA, VGA_MARROM, VGA_CINZA_CLARO,
    VGA_CINZA_ESCURO, VGA_AZUL_CLARO, VGA_VERDE_CLARO, VGA_CIANO_CLARO,
    VGA_VERMELHO_CLARO, VGA_MAGENTA_CLARO, VGA_AMARELO, VGA_BRANCO
};

void vga_init(void);
void vga_limpar(void);
void vga_set_cor(unsigned char letra, unsigned char fundo);
void vga_putchar(char c);
void vga_print(const char *s);
void vga_print_num(int value);          /* decimal */
void vga_print_hex(unsigned int value); /* 0x...   */

#endif
