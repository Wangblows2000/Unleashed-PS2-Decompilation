#!/bin/sh
# Host equality run of the state of a motion from a matrix (0x0054EDA0 with its quaternion 0x0054DAB0, src/platform/dc_cast.c) against the translated originals.
# usage (from ports/dreamcast): sh tests/asm_c/test_mstate.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-60000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_mstate: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_mstate.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -O1 -w -ffp-contract=off -frounding-math -fno-pie -no-pie -fno-strict-aliasing -ffunction-sections -fdata-sections -Wl,-Ttext-segment=0x58000000 -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all -Wl,-z,lazy"; S=src/platform/dc_cast.c
for a in 0054EDA0 0054DC90 0054DAB0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/func_0054EDA0/orig_0054EDA0/g' -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$PY - > $T/rom.bin <<'P'
import struct, sys   # the table of the next axis (0x0076D6C0), from the original
f = open('../../orig/SLUS_218.46', 'rb').read(); po, = struct.unpack_from('<I', f, 28); n, = struct.unpack_from('<H', f, 44); o = bytearray(0x10000)
for i in range(n):
    t, at, v, p, size = struct.unpack_from('<5I', f, po + 32 * i); lo, hi = max(v, 0x760000), min(v + size, 0x770000)
    if t == 1 and lo < hi: o[lo - 0x760000:hi - 0x760000] = f[at + lo - v:at + hi - v]
sys.stdout.buffer.write(o)
P
cat > $T/h.cpp <<'C'
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define H 0x30000000u
extern "C" { volatile u32 dc_mips_argsp; void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
u32 orig_0054EDA0(u32, u32), __wrap_func_0054EDA0(u32, u32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); } static f32 rf(f32 k) { return ((int)(rnd() % 20001) - 10000) * 1e-4f * k; }
static long way[4];
int main(int, char **v) {
    if (mmap(PT(H), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x760000), 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    { FILE *f = fopen(v[2], "rb"); if (!f || fread(PT(0x760000), 1, 0x10000, f) != 0x10000) return 2; fclose(f); }
    fesetround(FE_TOWARDZERO); const long N = atol(v[1]); const u32 M = H + 0x100, S = H + 0x400; static uint8_t m0[0x1000], m1[0x1000]; long bad = 0;
    for (long i = 0; i < N; i++) {
        for (u32 a = H; a < H + 0x1000; a += 4) F(a) = rf(300);
        f32 q[4]; for (f32 &x : q) x = rf(1); if (rnd() % 3 == 0) q[rnd() % 4] = 0; if (rnd() % 4 == 0) { q[0] = q[1] = q[2] = q[3] = 0; q[rnd() % 4] = 1; if (rnd() & 1) q[rnd() % 4] = rnd() & 1 ? 1 : -1; }
        f32 l = sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]); if (l < 1e-3f) { q[3] = 1; l = 1; } for (f32 &x : q) x /= l;
        const f32 x = q[0], y = q[1], z = q[2], w = q[3], k = rnd() % 8 ? 1 : 1 + rf(0.5f);
        const f32 r[9] = { 1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y), 2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x), 2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y) };
        for (int c = 0; c < 3; c++) for (int e = 0; e < 3; e++) F(M + 16 * c + 4 * e) = r[3 * c + e] * k;
        if (rnd() % 3) for (int c = 0; c < 4; c++) F(M + 16 * c + 12) = c == 3;
        const f32 a = F(M), b = F(M + 20), c = F(M + 40); way[a + b + c > 0 ? 0 : c > a && c > b ? 3 : b > a ? 2 : 1]++;
        memcpy(m0, PT(H), 0x1000);
        orig_0054EDA0(M, S); memcpy(m1, PT(H), 0x1000); memcpy(PT(H), m0, 0x1000); __wrap_func_0054EDA0(M, S);
        if (memcmp(m1, PT(H), 0x1000) && bad++ < 3) for (u32 o = 0; o < 0x1000; o += 4) if (memcmp(m1 + o, PT(H + o), 4)) { printf("test_mstate: case %ld +0x%x: %08x, now %08x\n", i, o - 0x400, *(u32 *)(m1 + o), W(H + o)); break; }
    }
    printf("test_mstate: %ld matrices (trace %ld, x %ld, y %ld, z %ld), %ld differ\n", N, way[0], way[1], way[2], way[3], bad); return bad != 0 || !way[0] || !way[1] || !way[2] || !way[3];
}
C
$CXX -c -o $T/h.o $T/h.cpp
run() { gcc -O1 -w -fno-pie -ffp-contract=off -frounding-math -fno-strict-aliasing -ffunction-sections -fdata-sections -Isrc/platform -c -o $T/s.o $1; $CXX -o $T/x $T/h.o $T/m_*.o $T/s.o -lm && timeout 100 $T/x $N $T/rom.bin; }
run $S
neg() { sed "$2" $S > $T/n.c; cmp -s $T/n.c $S && { echo "test_mstate: control ($1) did not apply"; exit 1; }
  if run $T/n.c > $T/out 2>&1; then echo "test_mstate: control ($1) passed"; exit 1; fi; echo "test_mstate: negative control ($1) FAILs as required"; }
neg "largest on the diagonal" 's/if (!(c <= m\[5 \* i\])) i = 2;/;/'
neg "sign" 's/q\[3\] = d \* (m\[4 \* j + k\] - m\[4 \* k + j\]);/q[3] = d * (m[4 * k + j] - m[4 * j + k]);/'
neg "centre" 's/s\[16 + i\] = c; s\[20 + i\] = c;/s[16 + i] = c;/'
echo "test_mstate: PASS"
