#ifndef KERNELOS_KEYBOARD_H
#define KERNELOS_KEYBOARD_H

/* Teclado PS/2 por polling: a gente fica perguntando pra porta 0x64
 * se chegou tecla. Simples de entender; interrupcao fica pra depois. */

int  teclado_tem_tecla(void); /* 1 se tem scancode esperando */
char teclado_ler_char(void);  /* traduz scancode -> caractere (0 = ignora) */

#endif
