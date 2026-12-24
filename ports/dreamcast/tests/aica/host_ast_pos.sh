#!/bin/sh
# host_ast_pos.c against src/aica/aica_ast.c (or the file given: an older version to compare with)
set -e
cd "$(dirname "$0")/../.."
d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
grep -v '^#include' "${1:-src/aica/aica_ast.c}" | sed '/^extern .*dc_dma_\(aica\|wait\)(/d' > "$d/ast.inc"
sed -i 's/^typedef uint32_t dc_dma_ticket;/&\nstatic dc_dma_ticket (*dc_dma_aica)(uint32_t, const void *, size_t, unsigned, void *, void *); static void (*dc_dma_wait)(int, dc_dma_ticket);/' "$d/ast.inc"
gcc -O1 -g -fsanitize=address,undefined -Wall -Wno-unused -Wno-misleading-indentation -Itests/aica/hoststub -Isrc/aica -I"$d" -include stdio.h -include stdlib.h -include string.h -include malloc.h -include src/aica/aica_ast.h -o "$d/t" tests/aica/host_ast_pos.c -lm
ASAN_OPTIONS=detect_leaks=0 "$d/t" | sed 's/^AICA-AST.*//; /^$/d'
