#!/bin/sh
# Host check of src/game/asm_c/csd_node_0028A380.cpp against the decomp units it folds into one (the definitions the
# game linked before: src/gameplay s12j 0028A380, t86 / t90 / t87 / t106 / t89 matrix-stack leaves, family leaves
# 0028DEA0 / D670 / F730 / F7B0). -m32 so the PS2 image's 32-bit pointers are host pointers; SSE float math (no x87
# excess precision), -ffp-contract=off as the game build; freestanding (no 32-bit libc needed): the image is a
# linker section at 0x00800000, cos / sin are pure stub functions. Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_csd_node.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
R=../..
if ! echo 'void _start(){}' | g++ -m32 -nostdlib -static -x c++ - -o /dev/null 2>/dev/null; then echo "test_csd_node: SKIP (no g++ -m32)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_csd_node.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -m32 -msse2 -mfpmath=sse -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -fno-exceptions -fno-rtti -ffreestanding -fno-stack-protector -fno-builtin -I$R/include -DFAMILY_INSTANCE=0"
SYMS="-nostdlib -static -Wl,-Ttext-segment=0x58000000 -Wl,--section-start=.ps2img=0x00800000"
for s in 00873164 00873168 0087316C 008813C0 008813C4 008813F8; do SYMS="$SYMS -Wl,--defsym,D_$s=0x$s"; done
REF="$R/src/gameplay/s12j_func_0028A380.cpp $R/src/gameplay/t86_func_0028D690.cpp $R/src/gameplay/t90_func_0028DA40.cpp
     $R/src/gameplay/t90_func_0028D8F0.cpp $R/src/gameplay/t87_func_0028D7C0.cpp $R/src/gameplay/t106_func_0028DB90.cpp
     $R/src/gameplay/t89_func_0028DD60.cpp $R/src/families/w20_h_0028DEA0.cpp $R/src/families/w20_h_0028D670.cpp
     $R/src/families/w13_small_scale_two_f32_by_data.cpp $R/src/families/w13_leaf_get_f32_data.cpp"
k=0; OBJ=""
for f in $REF; do k=$((k + 1)); $CXX -c $f -o $T/r$k.o; OBJ="$OBJ $T/r$k.o"; done
$CXX -c tests/asm_c/test_csd_node.cpp -o $T/t.o
$CXX -Dfunc_0028A380=nat_0028A380 -c src/game/asm_c/csd_node_0028A380.cpp -o $T/n.o
$CXX $SYMS -o $T/t $T/t.o $T/n.o $OBJ
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/game/asm_c/csd_node_0028A380.cpp > $T/mut.cpp
  if cmp -s src/game/asm_c/csd_node_0028A380.cpp $T/mut.cpp; then echo "test_csd_node: negative control ($1) did not apply"; exit 1; fi
  $CXX -Dfunc_0028A380=nat_0028A380 -c $T/mut.cpp -o $T/m.o && $CXX $SYMS -o $T/m $T/t.o $T/m.o $OBJ
  if ! $T/m > $T/mut.out; then echo "test_csd_node: negative control ($1) FAILs as required"
  else echo "test_csd_node: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "D690 operand order" 's/D_0087316C->c = D_00873168->c + (D_00873168->a \* x + D_00873168->b \* y);/D_0087316C->c = (D_00873168->c + D_00873168->a * x) + D_00873168->b * y;/'
neg "DA40 anchor" 's/    D_0087316C->f = b;/    D_0087316C->f = D_00873168->f + b;/'
neg "D670 source = stack top" 's/    D_00873168 = cn_top();.*$//'
neg "rotation sign" 's/f32 ns = -1.0f \* sn;/f32 ns = sn;/'
neg "rotation + 0.0f" 's/D_0087316C->p1C->a = a2 \* cs + D_00873168->p1C->b \* ns + 0.0f;/D_0087316C->p1C->a = a2 * cs + D_00873168->p1C->b * ns;/'
neg "scale copies c / f only when dst != src" 's/        D_0087316C->c = D_00873168->c;\n        D_0087316C->f = D_00873168->f;//; s/        if (D_0087316C->p1C) \*D_0087316C->p1C = \*D_00873168->p1C;\n    }\n}/    }\n}/; /^CN_INL void cn_dd60/,/^}/ s/D_0087316C->f = D_00873168->f;/D_0087316C->f = D_00873168->c;/'
neg "second scale only with keep" 's/        if (ex) cn_dd60(sx, sy);/        cn_dd60(sx, sy);/'
neg "h aspect divide" 's|h = h \* (D_008813F8 / sc);|h = h * D_008813F8 / sc;|'
neg "copy4 p18 e" 's/            D_0087316C->p18->e = D_00873168->p18->e;//'
neg "colour multiply / 255" 's|me.b\[i\] \* pc.b\[i\] / 255|me.b[i] * pc.b[i] / 256|'
neg "0x800 keep reads p18 e" 's/                sy = m->p18->e;/                sy = m->p18->a;/'

# --- func_0028AA10 (src/game/asm_c/csd_quad_0028AA10.cpp) against v01 0028AA10 + s161 0028C280 + the family leaves
for s in 008813D0 008813D4; do SYMS="$SYMS -Wl,--defsym,D_$s=0x$s"; done
CQ="g++ -m32 -msse2 -mfpmath=sse -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -fno-exceptions -fno-rtti -ffreestanding -fno-stack-protector -fno-builtin -I$R/include"
$CQ -c $R/src/gameplay/v01_func_0028AA10.cpp -o $T/q1.o
$CQ -c $R/src/gameplay/s161_func_0028C280.cpp -o $T/q2.o
$CQ -DFAMILY_INSTANCE=0 -c $R/src/families/w20_g_0028F6D0.cpp -o $T/q3.o
$CQ -DFAMILY_INSTANCE=2 -c $R/src/families/w20_two_f32_out_globals.cpp -o $T/q4.o
$CQ -DFAMILY_INSTANCE=0 -c $R/src/families/w13_small_scale_two_f32_by_data.cpp -o $T/q5.o
$CQ -DFAMILY_INSTANCE=0 -c $R/src/families/w13_leaf_get_f32_data.cpp -o $T/q6.o
QOBJ="$T/q1.o $T/q2.o $T/q3.o $T/q4.o $T/q5.o $T/q6.o"
$CQ -c tests/asm_c/test_csd_quad.cpp -o $T/qt.o
$CQ -Dfunc_0028AA10=nat_0028AA10 -c src/game/asm_c/csd_quad_0028AA10.cpp -o $T/qn.o
$CQ $SYMS -o $T/q $T/qt.o $T/qn.o $QOBJ
$T/q
negq() {
  sed "$2" src/game/asm_c/csd_quad_0028AA10.cpp > $T/mut.cpp
  if cmp -s src/game/asm_c/csd_quad_0028AA10.cpp $T/mut.cpp; then echo "test_csd_quad: negative control ($1) did not apply"; exit 1; fi
  $CQ -Dfunc_0028AA10=nat_0028AA10 -c $T/mut.cpp -o $T/m.o && $CQ $SYMS -o $T/m $T/qt.o $T/m.o $QOBJ
  if ! $T/m > $T/mut.out; then echo "test_csd_quad: negative control ($1) FAILs as required"
  else echo "test_csd_quad: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
negq "C280 both results before the stores" 's/    out\[0\] = x;//; s/    f32 x = m\[2\] + (m\[0\] \* v\[0\] + m\[1\] \* v\[1\]);/    out[1] = y; f32 x = m[2] + (m[0] * v[0] + m[1] * v[1]); out[0] = x; if (0)/'
negq "C280 sum order" 's/f32 y = m\[5\] + (m\[3\] \* v\[0\] + m\[4\] \* v\[1\]);/f32 y = (m[5] + m[3] * v[0]) + m[4] * v[1];/'
negq "offset scale word" 's/    oy = oy \* D_008813C4;/    oy = oy * D_008813C0;/'
negq "aspect k / global" 's|f32 inv = k / D_008813F8;|f32 inv = D_008813F8 / k;|'
negq "source y restored" '0,/                \*py \*= inv;/ s/                \*py \*= inv;//'
negq "12-byte path pivot order" 's/                d->y \*= sy;\n                d->x += cx;/XX/; /V12\* d = /,/^    }/ s/                d->x \*= sx;/                d->x *= sy;/'
