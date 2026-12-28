#!/bin/sh
# tests/sh4/lzdec.c on the interpreter sh4run; then faults put into the line loops: each must show.
# usage (from ports/dreamcast, after . ./env.sh): sh tests/sh4/lzdec.sh [another dc_zram.c]
set -e
cd "$(dirname "$0")/../.."
O=$(mktemp -d "${TMPDIR:-/tmp}/lzdec.XXXXXX"); trap 'rm -rf "$O"' EXIT
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
mkdir -p $O/s/mem
t() { cp "$1" $O/s/mem/dc_zram.c
    sh-elf-gcc -ml -m4-single -O2 -w -DDC_NOSTATS $2 -I$O/s -Isrc -Isrc/mem -Isrc/pvr -Itests/sh4 -ffunction-sections -fdata-sections -nostartfiles -Wl,--gc-sections,-Ttext=0x8C010000,-e,__start -o $O/t.elf tests/sh4/lzdec.c -lgcc
    timeout 40 $O/sh4run -m $O/t.elf; }   # a wrong decoder may not end
ok() { grep -q "LZDEC PASS" "$1" && grep -q "LZCMP PASS" "$1" && grep -q "period 9" "$1" && ! grep -q WRONG "$1"; }   # to its last line
t "${1:-src/mem/dc_zram.c}" | tee $O/out; ok $O/out
[ -z "$1" ] || exit 0
n=0
for f in 's/#96,r0/#48,r0/' 's/and     r2,r13/mov     r2,r13/' 's/cmp\/eq  #12,r0/cmp\/eq  #16,r0/' 's/#-24,r3/#-20,r3/' 's/mov     r6,r11/mov     r2,r11/' 's/mov.l   @r3,r1/mov     r0,r1/' 's/mov.l   r10,@(28,r6)/mov.l   r9,@(28,r6)/' \
    's/^"    mov     #-20,r13.n"$/"    nop\\n"/' 's/^"    add     #-32,r8.n"$/"    nop\\n"/' 's/or      r11,r9/nop/' 's/or      r13,r9/nop/'; do
    : > $O/o; sed "$f" src/mem/dc_zram.c > $O/f.c; ! cmp -s $O/f.c src/mem/dc_zram.c || { echo "LZDEC: fault $f not placed"; exit 1; }
    if t $O/f.c -DSMALL=300 2>/dev/null | cat > $O/o; ok $O/o; then echo "LZDEC FAIL: fault $f not seen"; exit 1; fi
    n=$((n + 1))
done
echo "LZDEC: $n faults seen"
