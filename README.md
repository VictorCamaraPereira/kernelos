# KernelOS

Um sistema operacional pequenininho, feito pra aprender como um computador
liga de verdade. Não é pra usar no dia a dia: é pra abrir o código, ler,
mexer e ver o que acontece.

Ele é escrito em Assembly (só o comecinho) e C, sem nenhuma biblioteca.
Tudo que aparece na tela, cada tecla lida e cada pedaço de memória
reservado passa por código que está aqui dentro.

## O que ele faz

- Liga pelo padrão **Multiboot** (o mesmo que o GRUB usa pra carregar
  um kernel), já em modo protegido de 32 bits.
- Escreve na **tela de texto VGA** (80x25, com cor e rolagem).
- Lê o **teclado PS/2** (com Shift e Caps Lock).
- Espelha tudo na **porta serial COM1** e também aceita comando por ela.
  É assim que dá pra testar sem janela, direto no terminal.
- Liga o **paging** do processador mapeando os primeiros 16 MiB
  (endereço virtual igual ao físico, pra começar simples).
- Tem um **alocador de memória** próprio: `kmalloc`/`kfree` com lista de
  blocos livres, divisão de bloco grande e junção dos vizinhos ao liberar.
- Tem um **shell** com comandos: `ajuda`, `echo`, `limpar`, `mem`,
  `memtest`, `cpu`, `cor`, `versao`, `reboot` e `desligar`.
- Na hora que liga, roda um autoteste do alocador e mostra se passou.

## Como compilar

Precisa de `gcc` com suporte a `-m32`, `binutils` (`as`/`ld`) e `make`.
No Ubuntu/Debian: `sudo apt install build-essential gcc-multilib`.

```sh
make            # gera build/kernelos.elf
make test-host  # testa o alocador no PC normal, sem emulador
```

## Como rodar

Com o QEMU instalado (`sudo apt install qemu-system-x86`):

```sh
make run         # janela com tela e teclado de verdade
make run-serial  # sem janela: shell pelo terminal (serial)
make test        # teste automático: manda comandos e confere as respostas
```

Pra gerar uma ISO que boota com GRUB (precisa de `grub-mkrescue` e `xorriso`,
pacotes `grub-pc-bin` e `xorriso` no Ubuntu/Debian):

```sh
make iso         # gera build/kernelos.iso
qemu-system-i386 -cdrom build/kernelos.iso -m 64
```

## Como o código é organizado

| Arquivo | O que faz |
| --- | --- |
| `boot/boot.S` | Cabeçalho Multiboot, monta a pilha e chama o C |
| `linker.ld` | Diz onde cada parte do kernel mora na memória (a partir de 1 MiB) |
| `kernel/kernel.c` | Entrada principal: liga tudo na ordem certa |
| `kernel/vga.c` | Tela de texto 80x25 em `0xB8000` |
| `kernel/keyboard.c` | Teclado PS/2 por polling (perguntando pra porta) |
| `kernel/serial.c` | Porta serial COM1 |
| `kernel/console.c` | Junta tela + serial num lugar só |
| `kernel/memory.c` | Paging + alocador `kmalloc`/`kfree` |
| `kernel/shell.c` | Leitura de linha e os comandos |
| `kernel/string.c` | `strlen`, `memcpy` etc. feitos na mão |
| `kernel/io.h` | Leitura/escrita nas portas do PC (`inb`/`outb`) |
| `tests/host_test.c` | Teste do alocador rodando no PC normal |

## O caminho que o boot faz

1. O GRUB (ou o QEMU com `-kernel`) lê o cabeçalho Multiboot, copia o
   kernel pra memória a partir de 1 MiB e pula pro `_start` em
   `boot/boot.S`, deixando em `EAX` um número mágico e em `EBX` o
   endereço das informações da máquina (quanta memória tem, etc.).
2. O `_start` monta uma pilha de 16 KiB e chama `kernel_main` em C.
3. O `kernel_main` liga a tela e a serial, lê quanta memória a máquina
   tem, prepara o heap de 4 MiB logo depois do kernel, liga o paging,
   roda o autoteste do alocador e entrega o controle pro shell.
4. O shell fica num loop: mostra `kernelos> `, lê a linha tecla por
   tecla (teclado ou serial), separa comando e argumento e executa.

## Limites de propósito

Pra continuar simples de ler, ele **não** tem: interrupções (tudo é
polling), sistema de arquivos, rede, processos, modo gráfico nem
proteção entre programas. Cada um desses é um próximo passo natural:
IDT + timer, depois driver de disco, depois um sistema de arquivos
simples, e por aí vai.

Detalhe do teclado: o mapa de teclas é o layout US. Num teclado ABNT2
alguns símbolos saem trocados; letras, números e Enter funcionam igual.

## Front de demonstração

Abra `front/index.html` no navegador pra ver a cara do projeto e testar a simulação.
