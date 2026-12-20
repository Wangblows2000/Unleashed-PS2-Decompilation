#!/bin/sh
# Host check of the native mesh-set frustum cull (src/platform/dc_meshcull.c): the cull math against an exact
# double-precision frustum and the original func_00516560 / 0x5160C0 / 0x528C40, and the wrapped mesh-set loops
# 0x523640 / 0x5327C0 / 0x532C40 against the originals run with the culled nodes hidden (tests/asm_c/test_meshcull.cpp).
# Originals = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer venv, as gamelink).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_meshcull.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_meshcull: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_meshcull.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'PYEOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['00523640', '005327C0', '00532C40', '00523900', '0052BEB0', '00516560', '00529070', '00532A40', '00532F30', '0052C660', '00533680', '00533220']
stub = {'00522D50', '00522D90', '00523300', '0052BAA0', '00536A60', '0051E640', '00523060', '0052F940', '0052CF60',
        '0052C140', '0052C090', '0052C270', '005184C0', '0067B078', '005371C0', '00523B80', '0051E810', '0051E9E0', '00536420'}   # harness: recording stubs, Matrix4_Multiply, sqrtf
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
PYEOF
# build/game/argmask_eff.txt rows of the closure
printf 'func_005160C0 2 1 0 -\nfunc_00516560 2 1 0 -\nfunc_00516C70 1 0 0 -\nfunc_00516E00 0 1 0 - k\nfunc_00518130 1 3 0 - k\nfunc_00518190 2 0 0 - k\nfunc_005181E0 1 0 0 - k\nfunc_00518230 3 0 0 - k\nfunc_005184C0 3 0 0 - k\nfunc_00523640 8 8 0 -\nfunc_00523900 2 0 0 -\nfunc_00528C40 0 0 0 -\nfunc_00529070 1 0 0 -\nfunc_0052BEB0 2 0 0 -\nfunc_005327C0 8 8 0 -\nfunc_00532C40 8 8 0 -\nfunc_0067B078 0 1 0 - k\nfunc_00532A40 8 8 0 -\nfunc_00532F30 8 8 0 -\nfunc_0052BC00 1 0 0 -\nfunc_0052C660 8 8 0 -\nfunc_00533680 8 8 0 -\nfunc_00533220 1 0 0 -\n' > $T/masks.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
W="-Wl,--wrap=func_00523640,--wrap=func_005327C0,--wrap=func_00532C40,--wrap=func_00523900,--wrap=func_0052BEB0,--wrap=func_00532A40,--wrap=func_00532F30,--wrap=func_0052C660,--wrap=func_00533680,--wrap=func_00533220"
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -Wl,-Ttext-segment=0x58000000 $W"
H="tests/asm_c/test_meshcull.cpp $T/m_*.cpp -x c"
$CXX -o $T/t $H src/platform/dc_meshcull.c -lm
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_meshcull.c > $T/mut.c
  if cmp -s src/platform/dc_meshcull.c $T/mut.c; then echo "test_meshcull: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c -lm && ! $T/m > $T/mut.out; then echo "test_meshcull: negative control ($1) FAILs as required"
  else echo "test_meshcull: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "near test without the radius" 's/if (z > r - mc_cam.zn) return 1;/if (z > -mc_cam.zn) return 1;/'
neg "far test without the radius" 's/if (z < -mc_cam.zf - r) return 2;/if (z < -mc_cam.zf) return 2;/'
neg "right plane from the left edge" 's|txa = ipx \* (x1 / cx)|txa = ipx * (x0 / -cx)|'
neg "top plane slope" 's|tya = ipy \* (y0 / -cy)|tya = ipy * (y1 / cy)|'
neg "side plane sign" 's/if ((mc_cam.xb \* z - x) \* mc_cam.xbc > r) return 3;/if ((mc_cam.xb * z + x) * mc_cam.xbc > r) return 3;/'
neg "radius without the matrix scale" 's/rad \* mc_sqrt(s2) \* MC_RAD_K/rad * MC_RAD_K/'
neg "scale bound without the cross terms" 's/float s2 = aa + ab + ac;/float s2 = aa;/'
neg "no margin" 's/#define MC_RAD_K 1.02f/#define MC_RAD_K 0.9f/'
neg "margin too wide" 's/#define MC_RAD_K 1.02f/#define MC_RAD_K 1.5f/'
neg "orthographic projection" 's/return mc_cam.ok \&\& MC_W(D_ORTHO) != 1u;/return mc_cam.ok;/'
neg "projection form" 's/if (MC_W(D_PROJ + 0x2C) != 0xBF800000u) return;/;/'
neg "camera cache key" 's/if (d) mc_cam_build();/if (!mc_cam.key[16]) mc_cam_build();/'
neg "projection near ignored" 's/if (pn < zn) zn = pn;/;/'
neg "projection far ignored" 's/if (pf > zf) zf = pf;/;/'
neg "culled set returns without the original reset" 's/if (mc_kind == 2 \&\& !(st \& 1u) \&\& mc_decide(fl)) st |= 1u;/if (mc_kind == 2 \&\& !(st \& 1u) \&\& mc_decide(fl)) return 1;/'
neg "mesh-set index" 's/const uint32_t ms = MC_W(sub + 8) + idx \* 0x24u;/const uint32_t ms = MC_W(sub + 8) + (idx ? idx - 1 : 0) * 0x24u;/'
neg "palette matrix index" 's/mc.pal ? mtx + (MC_W(ms + 0x14) << 6)/mc.pal ? mtx + (MC_W(ms + 0x10) << 6)/'
neg "repeat pass" 's/if (MC_W(D_REPEAT)) return 0;/;/'
neg "primitive-list vertices" 's/if (MC_W(ve) \& 0x00FF0000u) { mc_census(mc_kind, ve); return 0; }/;/'
neg "foreign object" 's/if (MC_W(D_OBJ) != obj || /if (/'
neg "context restored" 's/mc = prev; mc_kind = pk;/mc = prev;/'
neg "census counts culled sets" 's/    if (r <= 0) mc_census(mc_kind, ve);/    mc_census(mc_kind, ve);/'
neg "census quadwords" 's/c->n++; c->qwc += qwc;/c->n++; c->qwc += 1;/'
neg "object: node status ignored" 's/if (nst \&\& (MC_W(nst + (MC_W(ms + 0x10) << 2)) \& 1u)) continue;/;/'
neg "object: type mask" 's/if (mask != 0x80000000u \&\& !((ty \& mask \& 7u) \&\& (ty \& mask \& 0x300u))) continue;/;/'
neg "object: skinned sub-objects" 's/        if (ty \& 0x200u) continue;/        ;/'
neg "object: flags" 's/if ((flags \& 0x1101u) || MC_W(D_REPEAT)) return 0;/if (MC_W(D_REPEAT)) return 0;/'
neg "object: repeat pass" 's/if ((flags \& 0x1101u) || MC_W(D_REPEAT)) return 0;/if (flags \& 0x1101u) return 0;/'
neg "object: one visible set is enough" 's/            if (dc_meshcull_test(ms, mtx) <= 0) return 0;/            if (dc_meshcull_test(ms, mtx) <= 0 \&\& k) return 0;/'
neg "object: primitive-list set" 's/if (vi >= nvtx || (MC_W(vl + vi \* 8u) \& 0x00FF0000u)) return 0;/;/'
neg "instanced: the instance's matrix" 's/fl = MC_W(sub); mtx = MC_W(D_IMTX);/fl = MC_W(sub); mtx = mc.mtx;/'
neg "instanced: loop state" 's/        fl = MC_W(sub); mtx = MC_W(D_IMTX);/        mtx = MC_W(D_IMTX);/'
neg "instanced: the per-set reset passes through" 's/if (mc_kind == 1 \&\& !(st \& 1u)/if (mc_kind \&\& !(st \& 1u)/'
neg "instanced: status bit already set" 's/if (mc_kind == 3 \&\& !(st \& 1u) \&\& mc_decide(0)) st |= 1u;/if (mc_kind == 3 \&\& mc_decide(0)) st |= 1u;/'
