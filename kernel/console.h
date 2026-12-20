#ifndef KERNELOS_CONSOLE_H
#define KERNELOS_CONSOLE_H

/* Console = tela VGA + serial ao mesmo tempo.
 * O resto do kernel so fala com o console, sem saber dos dois. */

void console_init(void);
void console_limpar(void);
void console_set_cor(unsigned char letra, unsigned char fundo);
void kputchar(char c);
void kprint(const char *s);
void kprint_num(int value);
void kprint_hex(unsigned int value);

#endif
