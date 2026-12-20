# KernelOS - Makefile
# Precisa de: gcc (com suporte a -m32), binutils (as/ld) e make.
# Opcional: qemu-system-i386 pra rodar, grub-mkrescue + xorriso pra ISO.

CC      := gcc
AS      := as
LD      := ld

CFLAGS  := -m32 -std=gnu11 -O2 -Wall -Wextra \
           -ffreestanding -fno-builtin -fno-stack-protector \
           -fno-pic -fno-pie -mno-red-zone \
           -Ikernel
ASFLAGS := --32
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib

OBJETOS := build/boot.o \
           build/kernel.o build/console.o build/vga.o build/serial.o \
           build/keyboard.o build/memory.o build/string.o build/shell.o

all: build/kernelos.elf

build/kernelos.elf: $(OBJETOS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJETOS)
	@echo "Kernel pronto: $@"

build/boot.o: boot/boot.S
	@mkdir -p build
	$(AS) $(ASFLAGS) -o $@ $<

build/%.o: kernel/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c -o $@ $<

# ISO bootavel com GRUB (precisa de grub-mkrescue e xorriso)
iso: build/kernelos.iso

build/kernelos.iso: build/kernelos.elf grub.cfg
	@mkdir -p build/iso/boot/grub
	cp build/kernelos.elf build/iso/boot/kernelos.elf
	cp grub.cfg build/iso/boot/grub/grub.cfg
	grub-mkrescue -o $@ build/iso
	@echo "ISO pronta: $@"

# Roda no QEMU com janela (teclado e tela VGA de verdade)
run: build/kernelos.elf
	qemu-system-i386 -kernel build/kernelos.elf -m 64

# Roda sem janela: shell pela serial, bom pra testar rapido
run-serial: build/kernelos.elf
	qemu-system-i386 -kernel build/kernelos.elf -m 64 \
		-display none -serial stdio -monitor none

# Teste automatico sem janela: manda comandos pela serial e confere a saida
test: build/kernelos.elf
	./scripts/test-qemu.sh

# Teste do alocador compilado pro PC normal (nao precisa de QEMU)
test-host:
	@mkdir -p build
	$(CC) -std=gnu11 -Wall -Wextra -Ikernel \
		tests/host_test.c kernel/memory.c kernel/string.c \
		-o build/host_test
	./build/host_test

clean:
	rm -rf build

.PHONY: all iso run run-serial test test-host clean
