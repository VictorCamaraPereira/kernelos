#ifndef KERNELOS_MEMORY_H
#define KERNELOS_MEMORY_H

/* Memoria do KernelOS, em duas partes:
 *
 * 1) Paging: liga a traducao de enderecos do processador mapeando os
 *    primeiros 16 MiB "identidade" (endereco virtual = fisico). E o
 *    primeiro passo pra um dia isolar processos; hoje serve pra
 *    aprender como a tabela de paginas funciona de verdade.
 *
 * 2) Alocador (kmalloc/kfree): uma lista de blocos livres dentro de
 *    uma regiao fixa (o heap). kmalloc pega o primeiro bloco que cabe
 *    e corta o resto; kfree devolve e junta com os vizinhos livres.
 */

void paging_init(void);
int  paging_ligado(void);

void heap_init(void *inicio, unsigned int tamanho);
void *kmalloc(unsigned int tamanho);
void kfree(void *ptr);

unsigned int heap_total(void);
unsigned int heap_usado(void);
unsigned int heap_livre(void);
int heap_autoteste(void); /* 1 = passou */

#endif
