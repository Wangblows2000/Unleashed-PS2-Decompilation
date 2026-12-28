#!/bin/sh
# Host check of the native mesh-set frustum cull (src/platform/dc_meshcull.c): the cull math against an exact
# double-precision frustum and the original func_00516560 / 0x5160C0 / 0x528C40, the wrapped mesh-set loops
# 0x523640 / 0x5327C0 / 0x532C40 against the originals run with the culled nodes hidden, and the skinned loops
# 0x5233A0 / 0x52C2E0 against the originals run without the culled sets' leaf (tests/asm_c/test_meshcull.cpp).
# Originals = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer venv, as gamelink).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_meshcull.sh   (KEEP=1 keeps the dir; NEG=0: comparison only; TD=dir: work there)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_meshcull: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_meshcull.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'PYEOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['005239A0', '0052CA90', '00523640', '005327C0', '00532C40', '00523900', '0052BEB0', '00516560', '00529070', '00532A40', '00532F30', '0052C660', '00533680', '00533220', '005233A0', '0052C2E0', '00522F20', '0052CD10']
stub = {'00522D50', '00522D90', '00523300', '0052BAA0', '00536A60', '0051E640', '00523060', '0052F940', '0052CF60',
        '0052C140', '0052C090', '0052C270', '005184C0', '0067B078', '005371C0', '00523B80', '0051E810', '0051E9E0', '00536420',
        '00522E50', '00536110', '005371F0', '00537220', '00529DB0', '00529C50', '00529FC0', '0052F570', '005246B0', '0052AF30'}   # harness: recording stubs, Matrix4_Multiply, sqrtf
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
PYEOF
# build/game/argmask_eff.txt rows of the closure
printf 'func_005160C0 2 1 0 -\nfunc_00516560 2 1 0 -\nfunc_00516C70 1 0 0 -\nfunc_00516E00 0 1 0 - k\nfunc_00518130 1 3 0 - k\nfunc_00518190 2 0 0 - k\nfunc_005181E0 1 0 0 - k\nfunc_00518230 3 0 0 - k\nfunc_005184C0 3 0 0 - k\nfunc_00523640 8 8 0 -\nfunc_00523900 2 0 0 -\nfunc_00528C40 0 0 0 -\nfunc_00529070 1 0 0 -\nfunc_0052BEB0 2 0 0 -\nfunc_005327C0 8 8 0 -\nfunc_00532C40 8 8 0 -\nfunc_0067B078 0 1 0 - k\nfunc_00532A40 8 8 0 -\nfunc_00532F30 8 8 0 -\nfunc_005239A0 8 8 0 -\nfunc_0052CA90 8 8 0 -\nfunc_0052BC00 1 0 0 -\nfunc_0052C660 8 8 0 -\nfunc_00533680 8 8 0 -\nfunc_00533220 1 0 0 -\nfunc_005233A0 8 8 0 -\nfunc_0052C2E0 8 8 0 -\nfunc_00522F20 2 0 0 -\nfunc_0052CD10 2 0 0 -\nfunc_00522DF0 1 0 0 -\nfunc_00522D50 8 8 0 -\nfunc_00522D90 8 8 0 -\nfunc_00522E50 3 0 0 -\nfunc_00536110 1 0 0 -\nfunc_005371F0 0 0 0 -\nfunc_00537220 3 0 0 -\nfunc_00529DB0 1 0 0 -\nfunc_00529C50 0 4 0 -\nfunc_00529FC0 1 0 0 -\nfunc_0052F570 3 0 0 -\nfunc_0052BAA0 1 0 0 -\nfunc_00523300 1 0 0 -\n' > $T/masks.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
W="-Wl,--wrap=func_00523640,--wrap=func_005327C0,--wrap=func_00532C40,--wrap=func_00532A40,--wrap=func_00532F30,--wrap=func_005239A0,--wrap=func_0052CA90,--wrap=func_0052C660,--wrap=func_00533680,--wrap=func_00533220,--wrap=func_005233A0,--wrap=func_0052C2E0,--wrap=func_00522D50,--wrap=func_00522D90,--wrap=func_00522F20,--wrap=func_0052CD10"
CF="-O1 -w -fno-pie -fno-strict-aliasing -ffp-contract=off -Isrc/platform"
CXX="g++ $CF -no-pie -Wl,-Ttext-segment=0x58000000 $W"
H=""   # the harness and the originals, compiled once; each mutant only compiles dc_meshcull.c and links
for f in tests/asm_c/test_meshcull.cpp $T/m_*.cpp; do o=$T/${f##*/}.o; g++ $CF -c -o $o $f; H="$H $o"; done
H="$H -x c"
$CXX -o $T/t $H src/platform/dc_meshcull.c -lm
$T/t
# the target's calling convention, which the host run cannot see: no native writes a new value into its caller's stack
SHCC=/opt/toolchains/sh-elf/bin/sh-elf-gcc
slots() { $SHCC -ml -m4-single -O2 -mfsrra -ffp-contract=off -ffunction-sections -w -Isrc/platform -c -o $T/sh.o $1 && python3 tools/audit/argslots.py $T/sh.o; }
if [ -x $SHCC ]; then
  slots src/platform/dc_meshcull.c
  sed 's/^\(uint32_t __wrap_func_00532C40(\)MC_ARGS4/\1MC_ARGS/' src/platform/dc_meshcull.c > $T/mut.c
  cmp -s src/platform/dc_meshcull.c $T/mut.c && { echo "test_meshcull: negative control (argument slots) did not apply"; exit 1; }
  if slots $T/mut.c; then echo "test_meshcull: negative control passed: the test cannot see a wrong argument slot"; exit 1
  else echo "test_meshcull: negative control (argument slots) FAILs as required"; fi
fi
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_meshcull.c > $T/mut.c
  if cmp -s src/platform/dc_meshcull.c $T/mut.c; then echo "test_meshcull: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c -lm && ! $T/m > $T/mut.out; then echo "test_meshcull: negative control ($1) FAILs as required"
  else echo "test_meshcull: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
[ "$NEG" = 0 ] && exit 0
neg "object draw: reset words" 's/if (o != 0x158) MC_W/if (o != 0x15C) MC_W/'
neg "object draw: flag word" 's/D_(0xC0) = flags >> 1 \& 1;/D_(0xC0) = flags \& 1;/'
neg "object draw: end words" 's/D_(0x118) = 0; D_(0x124) = 0; }/D_(0x118) = 0; }/'
neg "kept palette matrix: another matrix" 's/(how \& MC_PAL) \&\& mc_pal.mvp != m)/(how \& MC_PAL) \&\& !mc_pal.mvp)/'
neg "kept light matrix: another matrix" 's/(mc_pal.light != m || MC_W(D_LIGHT))/(!mc_pal.light || MC_W(D_LIGHT))/'
neg "kept light matrix: reload" 's/(mc_pal.light != m || MC_W(D_LIGHT))/mc_pal.light != m/'
neg "kept palette matrix: the other draw" 's/            mc_pal.mvp = mc_pal.light = 0;/            ;/'
neg "near test without the radius" 's/if (z > r - mc_cam.zn) k |= 1u;/if (z > -mc_cam.zn) k |= 1u;/'
neg "centre test: far plane" 's/z > c\[0\] || c\[1\] > z/z > c[0]/'
neg "centre test: a side plane" 's/ || c\[5\] \* z > y//'
neg "centre test: slope of another side" 's/c\[3\] \* z > x/c[2] * z > x/'
neg "centre test at the first set: another matrix" 's/mc_centre(ms, how \& MC_PAL ? mtx + (MC_W(ms + 0x14) << 6) : mtx, /mc_centre(ms, mtx, /'
neg "far test without the radius" 's/if (z < -mc_cam.zf - r) k |= 2u;/if (z < -mc_cam.zf) k |= 2u;/'
neg "right plane from the left edge" 's|txa = ipx \* (x1 / cx)|txa = ipx * (x0 / -cx)|'
neg "top plane slope" 's|tya = ipy \* (y0 / -cy)|tya = ipy * (y1 / cy)|'
neg "side plane sign" 's/if ((mc_cam.xb \* z - x) \* mc_cam.xbc > r) k |= 8u;/if ((mc_cam.xb * z + x) * mc_cam.xbc > r) k |= 8u;/'
neg "scale bound without the cross terms" 's/float s2 = aa + ab + ac;/float s2 = aa;/'
neg "box: a half size left out" 's/ + __builtin_fabsf((t) \* zz sg c##z)//'
neg "box: near plane without the box" 's/if (z + mc_cam.zn > __builtin_fabsf(zx) + /if (z + mc_cam.zn > /'
neg "box: another side's slope" 's/MC_SIDE(y, mc_cam.yb, -);/MC_SIDE(y, mc_cam.ya, -);/'
neg "box: a side not asked" 's/ MC_SIDE(x, mc_cam.xb, -);//'
neg "box: x and y sizes exchanged" 's/(float)(int32_t)(w \& 0x3FFu), hy = s \* (float)(int32_t)(w >> 10 /(float)(int32_t)(w >> 10 \& 0x3FFu), hy = s * (float)(int32_t)(w /'
neg "box: a word that is none" 's/    if (w >> 30 != 1u) return 0;/    ;/'
neg "box: not asked in the loops" 's/if (!p \&\& !(p = mc_box(ms, m, MC_W(MC_W(ve + 4) + 0x10), x, y, z))) return k;/if (!p) return k;/'
neg "box: of a primitive list" 's/vi >= MC_W(obj + 0x18) || (MC_W(ve) \& 0x00FF0000u)/vi >= MC_W(obj + 0x18)/'
neg "no margin" 's/#define MC_RAD_K 1.02f/#define MC_RAD_K 0.9f/'
neg "margin too wide" 's/#define MC_RAD_K 1.02f/#define MC_RAD_K 1.5f/'
neg "orthographic projection" 's/return mc_cam.ok \&\& MC_W(D_ORTHO) != 1u;/return mc_cam.ok;/'
neg "projection form" 's/if (MC_W(D_PROJ + 0x2C) != 0xBF800000u) return;/;/'
neg "camera cache key" 's/if (d) mc_cam_build();/if (!mc_cam.key[16]) mc_cam_build();/'
neg "projection near ignored" 's/if (pn < zn) zn = pn;/;/'
neg "projection far ignored" 's/if (pf > zf) zf = pf;/;/'
neg "object: type mask" 's/if (mask != 0x80000000u \&\& !((ty \& mask \& 7u) \&\& (ty \& mask \& 0x300u))) continue;/;/'
neg "object: skinned sub-objects" 's/if (ty \& 0x200u) { if (pal) return 0; continue; }/;/'
neg "object: flags" 's/if ((flags \& 0x1101u) || MC_W(D_REPEAT)) return 0;/if (MC_W(D_REPEAT)) return 0;/'
neg "object: repeat pass" 's/if ((flags \& 0x1101u) || MC_W(D_REPEAT)) return 0;/if (flags \& 0x1101u) return 0;/'
neg "non-finite matrix" 's/if (!(mc_fin(r) \&\& mc_fin(x) \&\& mc_fin(y) \&\& mc_fin(z))) return MC_UNUSABLE;/if (!(mc_fin(r) \&\& mc_fin(x) \&\& mc_fin(y) \&\& mc_fin(z))) return 0x3Fu;/'
neg "skinned: bone count" 's/if (nmtx - 1u >= MC_SKIN_MAXB) return 0;/if (!nmtx) return 0;/'
neg "skinned: palette index outside the palette" 's/        if (b >= npal) return 0;/        ;/'
neg "skinned: render state" 's/if (rs \&\& rs != 1u \&\& rs != 3u \&\& !(rs == 0x10u \&\& fl == 0x31u)) { k->state++; return 0; }/;/'
neg "skinned: environment map with two bones" 's/!(rs == 0x10u \&\& fl == 0x31u)/rs != 0x10u/'
neg "skinned: state word of a culled set" 's/    MC_W(D_RSTATE) |= MC_W(D_MSTATE);/    ;/'
neg "skinned: environment matrix of a culled set (3)" 's/if (m == 3u) func_00536A60(3, MC_W(D_ENVM));/if (m == 3u) ;/'
neg "skinned: environment matrix of a culled set (0x10)" 's/else if (m == 0x10u) func_00536A60(2, MC_W(D_ENVM));/;/'
neg "skinned: the material s state bits" 's/const uint32_t rs = MC_W(D_RSTATE) | MC_W(D_MSTATE);/const uint32_t rs = MC_W(D_RSTATE);/'
neg "skinned: program key 0x2000" 's/if (MC_W(0x0089C900u) \&\& MC_W(0x0089C940u)) { k->state++; return 0; }/;/'
neg "skinned: 0x52CD10 draw modes" 's/if (mc_kind == 5 \&\& (MC_W(0x0089C924u) \& 0xFEu)) { k->state++; return 0; }/;/'
neg "skinned: vertex format" 's/if (fl != 0x11u \&\& fl != 0x31u) { k->fmt++; return 0; }/;/'
neg "skinned: primitive-list vertices" 's/if (MC_W(ve) \& 0x00FF0000u) { k->fmt++; return 0; }/;/'
neg "skinned: repeat pass" 's/if (MC_W(D_REPEAT)) { k->repeat++; return 0; }/;/'
neg "skinned: foreign object" 's/if (MC_W(D_OBJ) != obj || !(MC_W(sub) \& 0x200u) || /if (!(MC_W(sub) \& 0x200u) || /'
neg "skinned: light reload of a culled set (0x5233A0)" 's/if (MC_W(D_LIGHT)) func_00523300(D_LIGHTM);/;/'
neg "skinned: light reload of a culled set (0x52C2E0)" 's/if (MC_W(D_LIGHT)) func_0052BAA0(D_LIGHTM);/;/'
neg "skinned: a set the material skips" 's/if (v \&\& mc_kind == 4 \&\& mc_skin_decide()) {/if (mc_kind == 4 \&\& mc_skin_decide()) {/'
neg "skinned: 0x52C2E0 not culled" 's/if (v \&\& mc_kind == 5 \&\& mc_skin_decide()) {/if (v \&\& mc_kind == 6 \&\& mc_skin_decide()) {/'
neg "radius without the matrix scale" 's/rad \* q \* MC_RAD_K/rad * MC_RAD_K/'
neg "scale kept from another matrix" 's/if (m != last) { last = m; q = mc_stretch(m); }/if (!last) { last = m; q = mc_stretch(m); }/'
neg "a list that ends on a culled set: the reset's words" 's/    if (how \& MC_FLAGS) mc_reset_b(1, fl);/    ;/'
neg "a list that ends on a culled set: its node" 's/n \* 0x24u - 0x14u/n * 0x24u - 0x38u/'
neg "mesh-set index" 's/uint32_t ms = MC_W(sub + 8) + k \* 0x24u/uint32_t ms = MC_W(sub + 8) + (k ? k - 1 : 0) * 0x24u/'
neg "palette matrix index" 's/if (how \& MC_PAL) m = mtx + (MC_W(ms + 0x14) << 6);/if (how \& MC_PAL) m = mtx + (MC_W(ms + 0x10) << 6);/'
neg "repeat pass" 's/        known = MC_W(D_REPEAT);/        known = 0;/'
neg "foreign object" 's/if (!(how \& MC_CULL) \&\& MC_W(D_OBJ) == obj \&\& /if (!(how \& MC_CULL) \&\& /'
neg "foreign sub-object" 's/ \&\& MC_W(obj + 0x3C) + MC_W(D_SUBIDX) \* 0x14u == sub \&\& mc_cam_get()/ \&\& mc_cam_get()/'
neg "node status ignored" 's/        if (nst \&\& (MC_W(nst + (MC_W(ms + 0x10) << 2)) \& 1u)) continue;/        ;/'
neg "whole-object test: start of the loop" 's/k = mc_first.k; known = 1;/k = mc_first.k + 1; known = 1;/'
neg "whole-object test: earlier sub-objects" 's/if (sub < first) { k = n;/if (sub <= first) { k = n;/'
neg "whole-object test: left from another object" 's/^    mc_first.sub = 0;$/    ;/;s/mc_first.sub = 0; how |=/how |=/'
neg "reset 0x523900: status bits 0x22" 's/D_(0x100) = st \& 0x22u ? 1u : D_(0xC0);/D_(0x100) = D_(0xC0);/'
neg "reset 0x52BEB0: status bit 0x400" 's/    if (st \& 0x400u) {/    if (st \& 0x800u) {/'
neg "reset 0x52BEB0: mode bits" 's/(m \& 2u ? 0x8000u : 0u)/(m \& 2u ? 0x4000u : 0u)/'
neg "the draw's own test: inside" 's/if (v == 0x20 || v == 0x22) D_(0x100) = 1;/if (0) ;/'
neg "the draw's own test: near plane" 's/else if (v == 4) D_(0x108) = 1;/else if (0) ;/'
neg "the draw's own test: outside" 's/else if (v == 0x10) return v;/else if (0) ;/'
neg "previous material word" 's/    D_(0x7C) = D_(0x78);/    ;/'
neg "light matrix condition" 's/? !MC_W(0x0089C914u) \&\& (mc_pal.light/? MC_W(0x0089C914u) \&\& (mc_pal.light/'
neg "environment matrix slot" 's/case 8: func_0051E640(m, 2)/case 8: func_0051E640(m, 3)/'
neg "environment function" 's/, m, 2); break;$/, m, 3); break;/'
neg "render state" 's/    D_(0x134) = D_(0x134) | D_(0x138);/    ;/'
neg "material callback" 's/MC_W(D_MATCB) ? func_00522D90 : func_0052AF30/func_0052AF30/'
neg "camera kept over a material callback" 's/^    if (MC_W(D_MATCB)) mc_cam_again();$/    ;/'
neg "camera kept from object to object" 's/mc_part = 0.0f; mc_seen = 0;/mc_part = 0.0f;/;s/^    mc_seen = 1;$/    if (!mc_seen) mc_seen = 1;/'
neg "instanced: the instance's matrix" 's/, mtx = MC_W(D_IMTX);/, mtx = mc.mtx;/'
neg "instanced: status bit already set" 's/if (mc_kind == 3 \&\& !(st \& 1u) \&\& mc_decide()) st |= 1u;/if (mc_kind == 3 \&\& mc_decide()) st |= 1u;/'
neg "instanced: another rotation" 's/ | (p\[9\] ^ q\[9\])//'
neg "instanced: a matrix that is not affine" 's/(p\[3\] | p\[7\] | p\[11\] | q\[3\] | q\[7\] | q\[11\]) << 1 | //'
neg "instanced: an environment map" 's/ \&\& (!env || (env == 0x10u \&\& MC_W(D_ENVFN) == 0x0051E560u)) ? m : 0;/ ? m : 0;/'
neg "instanced: another environment function" 's/env == 0x10u \&\& MC_W(D_ENVFN) == 0x0051E560u/env == 0x10u/'
neg "instanced: a map by the whole matrix" 's/(env == 0x10u \&\& MC_W(D_ENVFN)/((env == 0x10u || env == 8u) \&\& MC_W(D_ENVFN)/'
neg "instanced: its matrix" 's/^                dc_gp_mvp(D_PROJ, m);$/                ;/'
neg "instanced: flat rings of another rotation" 's/!m || !mc_moved(last, m) || /!m || /'
neg "instanced: a hidden flat ring" 's/ || (l \&\& MC_W(l + (MC_W(D_NODE) << 2))))/)/'
neg "instanced: more flat rings than small ones" 's/i >= flat/i >= flat - 1/'
neg "skinned: only the first bone tested" 's/        k \&= mc_planes(ms, pal/        if (!i) k \&= mc_planes(ms, pal/'
neg "skinned: palette index list" 's/k \&= mc_planes(ms, pal + (b << 6), mc_stretch(pal + (b << 6)));/k \&= mc_planes(ms, pal + (i << 6), mc_stretch(pal + (i << 6)));/'
