#!/bin/sh
# Host check of dc_gp_light3 (src/platform/dc_gspacket.c) against the original func_00523180 / func_0052B900 (tools/bin2asm.py + tools/mips2c.py of SLUS_218.46): turned, scaled and
# mirrored matrices, light directions of length 0 too; at most 2e-5 apart (a few of 5 million words pass 3e-6: unevenly scaled matrices).  Without the determinant's sign it must fail.  usage (from ports/dreamcast): sh tests/asm_c/test_light3.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_light3: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_light3.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
printf 'func_00523180 3 0 0 -\nfunc_0052B900 3 0 0 -\n' > $T/masks.txt
for a in 00523180 0052B900; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
done
cat > $T/h.cpp <<'EOF'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
typedef uint32_t u32;
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
unsigned char *h_frame(unsigned) { abort(); }
void mips_bad_jump(const char *fn, u32 t) { abort(); }
void mips_trap_insn(const char *i, const char *fn) { abort(); }
#define SIG u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float
u32 func_00523180(SIG); u32 func_0052B900(SIG); void dc_gp_light3(u32, u32, u32, u32);
}
static double r1() { return rand() / (double)RAND_MAX * 2 - 1; }
int main() {
    float *const p = (float *)mmap((void *)0x00900000, 4096, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0), *const m = p, *const l = p + 16, *const a = p + 32, *const b = p + 48;
    if (p != (void *)0x00900000) return 2;
    dc_vu0_vf[0][3] = 1.0f; double worst = 0; u32 bad = 0; const u32 N = 200000;
    for (u32 i = 0; i < N; i++) {
        double q[4], n = 0; for (double &x : q) { x = r1(); n += x * x; } n = sqrt(n); for (double &x : q) x /= n;
        const double x = q[0], y = q[1], z = q[2], w = q[3], R[3][3] = { { 1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w) }, { 2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w) }, { 2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y) } };
        for (int j = 0; j < 3; j++) { const double s = (i & 1 ? 1 : exp(r1() * 3)) * (i % 5 || j ? 1 : -1); for (int k = 0; k < 3; k++) m[4 * j + k] = R[j][k] * s; m[4 * j + 3] = 0; }
        for (int k = 0; k < 3; k++) m[12 + k] = r1() * 1000; m[15] = 1;
        for (int j = 0; j < 4; j++) { double u[3], c = 0; for (double &v : u) { v = r1(); c += v * v; } for (int k = 0; k < 3; k++) l[4 * j + k] = i % 7 == (u32)j ? 0 : u[k] / sqrt(c); l[4 * j + 3] = 0; }
        for (u32 d = 0; d < 2; d++) {
            memset(a, 0x55, 128);
            (d ? func_0052B900 : func_00523180)(0x00900080, 0x00900040, 0x00900000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            dc_gp_light3(0x009000C0, 0x00900040, 0x00900000, d);
            for (int k = 0; k < 16; k++) { const double e = fabs((double)a[k] - b[k]); if (!(e <= 2e-5)) { if (!bad++) printf("case %u %u word %d: %g %g\n", i, d, k, a[k], b[k]); } else if (e > worst) worst = e; }
        }
    }
    printf("test_light3: %u cases, %u words apart, worst %.2g\n", 2 * N, bad, worst);
    return bad != 0;
}
EOF
{ echo '#include <stdint.h>'; sed -n '/^typedef float __attribute__((may_alias)) gp_f;/,/^}/p' src/platform/dc_gspacket.c; } > $T/n.c
C="-O1 -w -fno-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/h.cpp $T/m_*.cpp; do g++ $C -c -o $f.o $f; done
gcc $C -c -o $T/n.o $T/n.c; g++ -no-pie -Wl,-Ttext-segment=0x58000000 -o $T/t $T/*.cpp.o $T/n.o -lm; $T/t
sed 's/const int neg = det &&/const int neg = 0 \&\&/' $T/n.c > $T/x.c; cmp -s $T/n.c $T/x.c && exit 1
gcc $C -c -o $T/n.o $T/x.c; g++ -no-pie -Wl,-Ttext-segment=0x58000000 -o $T/x $T/*.cpp.o $T/n.o -lm; if $T/x > /dev/null; then echo "test_light3: control passed"; exit 1; else echo "test_light3: control (mirrored) differs as required"; fi
