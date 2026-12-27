#!/bin/sh
# usage (from ports/dreamcast): sh tests/mem/fkfind_host.sh      the last run has a fault (a new name cuts its chain) and must fail
set -e
cd "$(dirname "$0")/../.."
O=$(mktemp -d "${TMPDIR:-/tmp}/fkfind.XXXXXX"); trap 'rm -rf "$O"' EXIT
sed -n '/^#define FK_H /,/^static void fk_name/p' src/mem/dc_cold.c > $O/fk.h; sed -n '/^static void fk_name/,/^}/p' src/mem/dc_cold.c | tail -n +2 >> $O/fk.h
gcc -O2 -Wall -I$O -o $O/t tests/mem/fkfind_host.c; $O/t
sed -i "s|fk_next\[k\] = \*p; ||" $O/fk.h
gcc -O2 -w -I$O -o $O/t tests/mem/fkfind_host.c; if $O/t; then echo "FKFIND: fault not seen"; exit 1; else echo "FKFIND: fault seen"; fi
