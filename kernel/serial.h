#ifndef KERNELOS_SERIAL_H
#define KERNELOS_SERIAL_H

/* Porta serial COM1: tudo que vai pra tela tambem sai por aqui.
 * E assim que da pra testar o kernel sem janela, so pelo terminal
 * (qemu -serial stdio). E tambem aceita comando digitado por ela. */

void serial_init(void);
void serial_putchar(char c);
void serial_print(const char *s);
int  serial_tem_tecla(void); /* 1 se chegou algum byte */
char serial_ler(void);       /* le um byte (espera chegar) */

#endif
