#!/bin/sh
# Test of skipping dc_mips_argsp before decomp C/C++ callees (src/prof/patches/argsp_native.patch, on the merged tree).
# usage (from ports/dreamcast): tools/memguard.sh 1000 sh tests/asm_c/run_argsp_native.sh
#   GAMELINK=<patched gamelink.py> (default build-sh4/tp/an/gamelink.py = tools/gamelink.py + argsp_native.patch)
#   SCAN=1  also run tools/prof/argsp_readers.py (every linked object; slow)
# 1. argsp_reader() of the patched gamelink on real inputs: SDK alias, no unit, bin2asm translation, real decomp
#    units (all linked decomp units of a sample), every asm_c replacement, src/platform/dc_sifrpc.c, the two stand-ins.
# 2. Runtime (test_argsp_native.cpp): real translated caller func_008424B0, rows derived from argsp_reader().
set -e
cd "$(dirname "$0")/../.."
O=${ASMC_OUT:-build-sh4/test_argsp_native}; mkdir -p $O
GL=${GAMELINK:-build-sh4/tp/an/gamelink.py}; N=tests/asm_c/argsp_native
rows=$(python3 - "$GL" <<'PY'
import os, sys, types, glob, re
port = os.getcwd(); gl = sys.argv[1]
m = types.ModuleType('gamelink'); m.__file__ = os.path.join(port, 'tools', 'gamelink.py'); sys.path.insert(0, os.path.join(port, 'tools'))
exec(compile(open(gl).read(), m.__file__, 'exec'), m.__dict__)
R = m.argsp_reader; OUT = m.OUT
sdk = {}
for l in open('src/game/sdk_map.txt'):
    p = l.split('#')[0].split()
    if len(p) == 2: sdk[int(p[0], 16)] = p[1]
a_sdk = next(iter(sdk)); bad = 0
def chk(what, got, want):
    global bad
    print(f'argsp_native: rule: {what}: {"reader" if got else "no reader"}' + ('' if got == want else '  <-- WRONG'), file=sys.stderr)
    bad += got != want
chk(f'SDK alias {a_sdk:08X} -> {sdk[a_sdk]}', R(a_sdk, [('x', None)], sdk), True)
chk('address without a unit (trap stub)', R(0x00F00000, [], sdk), True)
chk('bin2asm translation', R(0x00553B30, [(os.path.join(OUT, 'bin2asm', 'asm', 'func_00553B30.cpp'), None)], sdk), False)
dec = sorted(glob.glob('../../src/gameplay/*.cpp'))[::25]
nr = sum(R(0x00100000 + k, [(p, None)], sdk) for k, p in enumerate(dec))
chk(f'{len(dec)} decomp units (every 25th of src/gameplay), readers among them: {nr}', nr > 0, False)
ac = [p for p in glob.glob('src/game/asm_c/*.cpp') if re.search(r'_[0-9A-F]{8}\.cpp$', p)]
na = sum(R(0x00100000 + k, [(p, None)], sdk) for k, p in enumerate(ac))
chk(f'{len(ac)} asm_c replacements, readers among them: {na}', na > 0, False)
chk('src/platform/dc_sifrpc.c as a native unit', R(0x00100000, [('src/platform/dc_sifrpc.c', None)], sdk), True)
rp = R(0x00553B30, [(f'{os.environ.get("N", "tests/asm_c/argsp_native")}/plain_00553B30.cpp', None)], sdk)
rr = R(0x00553B30, [(f'{os.environ.get("N", "tests/asm_c/argsp_native")}/reader_00553B30.cpp', None)], sdk)
chk('stand-in plain_00553B30.cpp', rp, False); chk('stand-in reader_00553B30.cpp', rr, True)
print(f'{int(rp)} {int(rr)} {bad}')
PY
)
set -- $rows; RP=$1; RR=$2; BAD=$3
[ "$BAD" = 0 ] || { echo "argsp_native: rule: FAIL"; exit 1; }
echo "argsp_native: rule: PASS"
B=build/game/bin2asm/asm; M=build-sh4/am/argmask_b6_eff.txt; [ -f "$M" ] || M=build/game/argmask_eff.txt
row() { sed "s/^func_00553B30 [0-9] [0-9] [0-9] /func_00553B30 8 0 $1 /" $M > $O/masks_$2.txt; }
row $RP plain; row $RR forced; row 0 bad   # the binary row of a native address with column 4 = 0, then the rule
for v in plain forced bad; do
  MIPS2C_MASKS=$O/masks_$v.txt MIPS2C_ARGSP=sel MIPS2C_FUNCS=build/game/funcaddrs.txt python3 tools/mips2c.py $B/func_008424B0.cpp $O/${v}_008424B0.cpp
done
pub() { grep -c "dc_mips_argsp = (u32)r_sp; [^;]*func_00553B30" $1 || true; }
echo "argsp_native: static: store before func_00553B30: plain $(pub $O/plain_008424B0.cpp), forced $(pub $O/forced_008424B0.cpp), bad $(pub $O/bad_008424B0.cpp)"
{ [ "$(pub $O/plain_008424B0.cpp)" = 0 ] && [ "$(pub $O/forced_008424B0.cpp)" = 1 ] && [ "$(pub $O/bad_008424B0.cpp)" = 0 ]; } || { echo "argsp_native: static: FAIL"; exit 1; }
CXX="g++ -O1 -w -fno-pie"
for v in plain forced bad; do $CXX -Dfunc_008424B0=${v}_func_008424B0 -Dfunc_00553B30=${v}_func_00553B30 -c $O/${v}_008424B0.cpp -o $O/${v}_c.o; done
$CXX -Dfunc_00553B30=plain_func_00553B30 -c $N/plain_00553B30.cpp -o $O/plain_e.o
$CXX -Dfunc_00553B30=forced_func_00553B30 -c $N/reader_00553B30.cpp -o $O/forced_e.o
$CXX -Dfunc_00553B30=bad_func_00553B30 -c $N/reader_00553B30.cpp -o $O/bad_e.o
$CXX -c tests/asm_c/test_argsp_native.cpp -o $O/test.o
g++ -no-pie -Wl,-Ttext-segment=0x40000000 $O/test.o $O/plain_c.o $O/plain_e.o $O/forced_c.o $O/forced_e.o $O/bad_c.o $O/bad_e.o -lpthread -o $O/test_argsp_native
$O/test_argsp_native
[ "${SCAN:-0}" = 1 ] && python3 tools/prof/argsp_readers.py || true
