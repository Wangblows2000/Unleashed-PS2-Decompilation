#!/bin/sh
# Host check of the GS / VIF packet builder native exact replacements (src/platform/dc_gspacket.c) against the original binary:
# all functions of its GAME_WRAPS and callees = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46
# (needs ../../orig and the rabbitizer venv, as gamelink), run side by side with the native code (test_gspacket.cpp).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_gspacket.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gspacket: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_gspacket.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]
todo = '005381A0 00522E50 000DF3A0 00528A10 00509D80 0051EDE0 005371C0 00523300 0052BAA0 00537960 005371A0 005371B0 00538210 00537D40 00536B00 005380D0 00536110 00537210 00537220 00536980 00536960 00536390 005363A0 005363C0 005363D0 00536410 00536420 00536940 00536CE0 00536A60 00537EA0 005371F0 00523B80 00523060 0052CF60 00527CE0 00536460'.split(); seen = {'00537310', '00537AE0', '00529FC0', '00529DB0', '00529C50'}
while todo:
    a = todo.pop()
    if a in seen: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
# wide_rows.txt: the rows of argmask_eff.txt with 64-bit arguments / results (their upper halves would be lost without)
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
# -DGP_NO_REC: all packets in full, as the original writes them; the register records against those: gp_rec.sh
CXX="g++ -DGP_NO_REC -O1 -w -Isrc/platform -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for f in $T/m_*.cpp tests/asm_c/test_gspacket.cpp; do o=${f##*/}; $CXX -c -o $T/${o%.cpp}.o $f; done
# the native packet close, alone out of dc_gamefast.c
{ sed -n '/^#include/p;/^#define S32/p;/^#define S16/p;/^typedef.*gf_u\(16\|32\)a;/p' src/platform/dc_gamefast.c; echo 'uint32_t func_00537AE0(uint32_t, uint32_t, uint32_t); extern uint32_t dc_gp_at; extern void dc_gp_gs_off(void) __attribute__((weak)), dc_gp_flush(void) __attribute__((weak));'
  sed -n '/^uint32_t __wrap_func_00537B60/,/^}/p' src/platform/dc_gamefast.c; } > $T/gf.c
gcc -O1 -w -fno-pie -fno-strict-aliasing -c -o $T/gf.o $T/gf.c
H="$T/test_gspacket.o $T/m_*.o $T/gf.o -x c"
$CXX -DDC_NOSTATS -o $T/t $H src/platform/dc_gspacket.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_gspacket.c > $T/mut.c
  if cmp -s src/platform/dc_gspacket.c $T/mut.c; then echo "test_gspacket: negative control ($1) did not apply"; exit 1; fi
  if $CXX -DDC_NOSTATS -o $T/m $H $T/mut.c && ! CASES=260000 $T/m > $T/mut.out; then echo "test_gspacket: negative control ($1) FAILs as required"
  else echo "test_gspacket: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
[ "$NEG" = 0 ] && exit 0
neg "constants: another cut of the addresses" 's/<= 0x3F8))) gp_vu.ok = 0;/<= 0x3F8))) ;/'
neg "constants: skin matrices over them" 's/if (n > 28) gp_vu.ok = 0;//'
neg "constants: tags of others" 's/if (dc_gp_at != t) { dc_gp_at = t; gp_vu.ok = 0; gp_gs_off(); }/dc_gp_at = t;/'
neg "constants: a mesh in VIF codes" 's/(!(fl \& 1) || dc_nnmesh_is([^;]*)) dc_gp_at/1) dc_gp_at/'
neg "mask: tags of others" '/^uint32_t __wrap_func_00523B80/,/^}/s/gp_known(GP_W(c + 0x24));/;/'
neg "programs: tags of others" '/^uint32_t __wrap_func_00536110/,/^}/s/gp_known(GP_W(c + 0x24));/;/'
neg "programs: another one" 's/(gp_vu.ok \& GP_PROG) \&\& gp_vu.prog == p/gp_vu.ok \& GP_PROG/'
neg "materials: tags of others" '/^static.*gp_material/,/^}/s/gp_known(GP_W(c + 0x24));/;/'
neg "materials: address" 's/uint32_t __wrap_func_005363D0(uint32_t s) { return gp_material(1, s)/uint32_t __wrap_func_005363D0(uint32_t s) { return gp_material(0, s)/'
neg "materials: pending VIFcode" 's/if (same) { GP_W(c + 0x48) = 0; return 0; }/if (same) return 0;/'
neg "materials: last qword" 's/gp_same(k, s, 4);/gp_same(k, s, 3);/'
neg "constants: a product over a matrix" 's/if (k == GP_MTX) gp_vu.ok \&= ~(uint32_t)GP_IN;//'
neg "skin matrices: row" 's/GP_QW(d + 16, s + 32);/GP_QW(d + 16, s + 48);/'
neg "tag: room" 's/if (room < (n << 4) + 16)/if (room <= (n << 4) + 16)/'
neg "fog: kept too long" 's/d |= x ^ gp_fog.k\[i\]; //'
neg "textures: number of tags" 's/GP_W(c + 0x3C) + n + 1;/GP_W(c + 0x3C) + n;/'
neg "textures: buffer met" 's/hi >= GP_W(0x0089CAC4u)/hi > GP_W(0x0089CAC4u)/'
neg "product packet: length" 's/gp_shut(g, c, v, 5 | 1 << 20);/gp_shut(g, c, v, 6 | 1 << 20);/'
neg "light matrix: reload word" 's/    GP_W(0x0089C698u) = 0;/    ;/'
neg "packet start" 's/GP_W(c + 0x30) = v;/GP_W(c + 0x30) = v + 16;/'
neg "cursor after a packet" 's/sz = (n \* 16 + 63) \& ~63u/sz = n * 16/'
neg "tag of a register packet" 's/GP_W(t + 0xC) = n | 0x51000000u;/GP_W(t + 0xC) = 0;/'
neg "pending VIFcode in the tag" 's/GP_W(t + 8) = GP_W(c + 0x48);/GP_W(t + 8) = 0;/'
neg "packet not on 64 bytes" 's/0xF000003Fu), 1)/0xF000000Fu), 1)/'
neg "kept data address" 's/GP_W(g + 0x14) = d + 16;/;/'
neg "mesh bits of the key" 's/(n0 \& 8) << 28;/0;/'
neg "program kept" 's/GP_W(0x0089C954u) = k;/;/'
neg "fog flag" 's/GP_W(0x0089C934u) = k |= 0x2000u;/k |= 0x2000u;/'
neg "other draw modes" 's/GP_W(0x0089C924u) \& 0xFC, 0)/0, 0)/'
neg "fog colour" 's/y << 8 | z << 16/z << 8 | y << 16/'
neg "Z write constant" 's/GP_W(0x0076BA18u) = GP_W(0x0076BA30u + 4 \* (i \& 0xFF));/;/'
neg "uncached accelerated alias" 's/| 0x30000000u;/;/'
neg "copy count" 's/\& 0x7FFF) + 1/\& 0x7FFF)/'
neg "unaligned source" 's/(uintptr_t)(s \& ~15u)/(uintptr_t)s/'
neg "unpack count" 's/(n << 16) | 0x6C000000u;/((n + 1) << 16) | 0x6C000000u;/'
neg "matrix VU address" 's/0x1FC, m, 4/0x1FD, m, 4/'
neg "register mark 64 bits" 's/if (r0 | r1)/if (r0)/'
neg "mark cleared" 's/GP_W(s + 8) = 0; GP_W(s + 12) = 0;//'
neg "empty register packet" 's/else o = d;//'
neg "program table" 's/hi ? 0x0076C340u : 0x0076BE80u/0x0076BE80u/'
neg "ref tag flush flag" 's/fl \& 1 ? call/fl \& 1 ? 1/'
neg "pending VIFcode of a ref tag" 's/GP_W(c + 0x48) = 0x11000000u;/;/'
neg "pending VIFcode cleared" 's/GP_W(c + 0x48) = 0;//'
neg "unpack tag length" 's/adr | (qwc << 16)/adr | qwc/'
neg "line taken without a fill, half written" 's/ \&\& n > 1) gp_line/) gp_line/'
