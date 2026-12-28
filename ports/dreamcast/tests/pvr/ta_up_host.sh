#!/bin/sh
# ta_up_host.c with ta_entry, ta_movca and ta_up as pvr_ta.h has them; its control must fail
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/ta_up.XXXXXX); trap 'rm -rf $T' EXIT
for f in 'uint32_t \*ta_entry(' 'void ta_movca(' 'void ta_up('; do sed -n "/^static inline $f/,/^}/p" src/pvr/pvr_ta.h; done > $T/ta_up.h
gcc -O2 -Wall -I$T tests/pvr/ta_up_host.c -o $T/t; $T/t
gcc -O2 -w -DBAD -I$T tests/pvr/ta_up_host.c -o $T/b; if $T/b; then echo "ta_up_host: the control passes"; exit 1; fi
