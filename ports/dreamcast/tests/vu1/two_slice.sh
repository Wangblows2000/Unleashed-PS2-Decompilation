#!/bin/bash
# tests/vu1/two_slice.sh OLD_STRIP.c [NEW]: two_slice.c on tests/sh4/sh4run.c (no emulator, no disc), after . ./env.sh.  OLD: dc_strip.c before the larger slices (git show 0b9efe002:ports/dreamcast/src/platform/dc_strip.c); the two may differ in slice() only (checked).
set -e
A=$(realpath "$1"); cd "$(dirname "$0")/../.."; B=${2:-src/platform/dc_strip.c}; O=$(mktemp -d "${TMPDIR:-/tmp}/two_slice.XXXXXX"); trap 'rm -r "${O:?}"' EXIT
python3 -I - $A $B $O/s.c <<'P'
import re, sys
a, b = (open(f).read() for f in sys.argv[1:3]); f = r'NI uint32_t slice\(.*?\n}\n'
x, y = re.search(f, a, re.S).group(0), re.search(f, b, re.S).group(0)
k = ', v->mem[505].u[0] & 64);'
assert a.replace(x, '') == b.replace(y, '').replace(k, ');') and x != y, 'more than slice() differs'
def r(s, p, q): assert s.count(p) == 1, (s.count(p), p); return s.replace(p, q)
n = r(r(r(y, 'f - 2', '(Z(1) ? f + 6 : f - 2)'), 'pair = 2 * n + SLICE_X', 'pair = Z(2) ? n : 2 * n + SLICE_X'), 'f < 18 ?', 'Z(3) ? 40 : f < 18 ?')
s = b.replace(y, x.replace('slice(', 'slice_old(').replace('const uint32_t nb)', 'const uint32_t nb, const uint32_t blend)') + n)
s = r(s, 'nb = slice(&b->ns', 'nb = (use_new ? slice : slice_old)(&b->ns')
s = r(s, '            layer(v, 1);\n', '            layer(v, !Z(4));\n')
s = r(s, 'runs(v, fam | DC_STRIP_LAYER2, h, b, c1', 'runs(v, Z(5) ? one : fam | DC_STRIP_LAYER2, h, b, c1')
s = r(s, 'v->tpc = pc; *pp = p;', 'v->tpc = pc; if (!Z(6)) *pp = p;')
i = s.index('AI uint32_t strip_run('); t = 'd[-8] = 0xE0000000u;'; j = s.index(t, i); s = s[:j] + 'd[-8] = Z(8) ? 0xF0000000u : 0xE0000000u;' + s[j + len(t):]
open(sys.argv[3], 'w').write(s)
P
F="$KOS_CFLAGS -g0 -O2 -mdiv=call-div1 -DDC_NOSTATS -Isrc/platform -Isrc -Isrc/pvr -Itests/vu1 -isystem third_party/sh4zam/include -DNDEBUG -w -DCASES=${CASES:-600}"
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
for k in src/platform/dc_strip_sh4 src/platform/dc_skin_sh4 src/platform/dc_strip_near_sh4 tests/sh4/bare; do kos-cc $F -c $k.c -o $O/$(basename $k).o; done
kos-cc $F -DSTRIP_C="\"$O/s.c\"" -c tests/vu1/two_slice.c -o $O/t.o
sh-elf-gcc -ml -m4-single -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start,--gc-sections -o $O/t.elf $O/t.o $O/dc_*.o $O/bare.o -lm -lc -lgcc
stdbuf -oL $O/sh4run -a $O/t.elf | tee $O/r
grep -q 'fault 0: .*: same$' $O/r && [ $(grep -c ': seen$' $O/r) = 9 ] && grep -q 'TWO_SLICE DONE' $O/r && echo 'TWO_SLICE PASS' || { echo 'TWO_SLICE FAIL'; exit 1; }
