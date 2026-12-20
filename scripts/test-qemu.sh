#!/bin/sh
# Teste automatico do KernelOS no QEMU, sem janela.
# Sobe o kernel, manda comandos pela porta serial e confere as respostas.
set -eu
cd "$(dirname "$0")/.."

QEMU="${QEMU:-qemu-system-i386}"
if ! command -v "$QEMU" >/dev/null 2>&1; then
    echo "QEMU nao encontrado ($QEMU). Instale qemu-system-x86 pra rodar este teste."
    exit 2
fi

SAIDA=$(printf 'ajuda\necho ola kernelos\nmem\nmemtest\ncpu\nversao\ndesligar\n' \
    | timeout 15 "$QEMU" -kernel build/kernelos.elf -m 64 \
        -display none -serial stdio -monitor none 2>/dev/null || true)

echo "$SAIDA"
echo "---- conferindo ----"
falha=0
for esperado in "KernelOS 0.1" "Paging ligado" "Autoteste do alocador: PASSOU" \
                "ola kernelos" "Heap:" "memtest: PASSOU" "Processador:" \
                "kernel educacional"; do
    case "$SAIDA" in
        *"$esperado"*) echo "  ok    $esperado" ;;
        *) echo "  FALHA nao achei: $esperado"; falha=1 ;;
    esac
done
[ "$falha" -eq 0 ] && echo "TESTE QEMU: PASSOU" || echo "TESTE QEMU: FALHOU"
exit "$falha"
