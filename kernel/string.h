#ifndef KERNELOS_STRING_H
#define KERNELOS_STRING_H

/* Funcoes de texto/memoria feitas na mao (sem libc nenhuma). */

typedef __SIZE_TYPE__ size_t; /* unsigned int no kernel (-m32) */

size_t strlen(const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
char *strcpy(char *dst, const char *src);
void *memset(void *dst, int value, size_t n);
void *memcpy(void *dst, const void *src, size_t n);
int memcmp(const void *a, const void *b, size_t n);

/* Numero -> texto. base 10 ou 16. Devolve quantos caracteres escreveu. */
int itoa(int value, char *out, int base);
int utoa(unsigned int value, char *out, int base);

#endif
