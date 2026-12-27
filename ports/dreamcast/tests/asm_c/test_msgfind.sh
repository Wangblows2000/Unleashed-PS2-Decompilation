#!/bin/sh
# Host check of the message look-up 0x0010C6C0 (src/game/asm_c/msg_find_0010C6C0.cpp) against the original binary (0x681890 = strcmp).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_msgfind.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_msgfind: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_msgfind.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
$PY tools/bin2asm.py 0010C6C0 > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=/dev/null python3 tools/mips2c.py $T/a.cpp $T/m.cpp
sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_0010C6C0/orig_0010C6C0/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m.cpp
cat > $T/h.cpp <<'H'
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <string>
#include <vector>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define U8 u32, u32, u32, u32, u32, u32, u32, u32
#define F8 f32, f32, f32, f32, f32, f32, f32, f32
static const u32 H = 0x00A00000; static u32 rs = 1; static u32 rnd(void) { rs = rs * 1664525u + 1013904223u; return rs >> 9; }
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
static u8 stk[4096] __attribute__((aligned(16))); u8 *h_frame(unsigned) { return stk; }
u32 func_00681890(U8 a, F8);
u32 orig_0010C6C0(U8, F8); void func_0010C6C0(u32, u32, u32);
}
u32 func_00681890(u32 a, u32 b, u32, u32, u32, u32, u32, u32, F8) { return (u32)strcmp((char *)(uintptr_t)a, (char *)(uintptr_t)b); }
static u32 nodes;
static u32 grow(u32 a, u32 b, u32 up) { if (a >= b) return 0; const u32 m = a + rnd() % (b - a), n = H + 0x1000 + 0x20 * m; M32(n + 8) = up; M32(n) = grow(a, m, n); M32(n + 4) = grow(m + 1, b, n); return n; }
static std::string name(void) {
    static const char *const p[] = { "", "N5Sonic7Message", "N5Sonic7Message10MsgGet", "N5Sonic7Message10MsgSet", "N5SonicA", "N5" }; std::string s = p[rnd() % 6];
    for (u32 n = rnd() % 5; n; n--) s += "ab\xC3Z"[rnd() % 4]; return s;
}
int main() {
    if (mmap((void *)(uintptr_t)H, 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    long bad = 0, hit = 0; const long N = 300000;
    for (long i = 0; i < N; i++) {
        std::vector<std::string> v; for (u32 n = rnd() % 41; n; n--) v.push_back(name());
        std::sort(v.begin(), v.end(), [](const std::string &a, const std::string &b) { return strcmp(a.c_str(), b.c_str()) < 0; });
        if (rnd() % 4) v.erase(std::unique(v.begin(), v.end()), v.end());   /* else with names twice */
        nodes = v.size();
        for (u32 j = 0; j < nodes; j++) { const u32 s = H + 0x4000 + 0x40 * j, h = H + 0x3000 + 8 * j; strcpy((char *)(uintptr_t)s, v[j].c_str()); M32(h) = s; M32(H + 0x1000 + 0x20 * j + 0xC) = h; }
        const std::string k = nodes && rnd() % 2 ? v[rnd() % nodes] : name(); strcpy((char *)(uintptr_t)(H + 0x100), k.c_str()); M32(H + 0x80) = H + 0x100; M32(H + 0x84) = H + 0x80;
        M32(H + 4) = grow(0, nodes, H + 4); M32(H + 0x90) = 1; M32(H + 0x94) = 2;
        orig_0010C6C0(H + 0x90, H, H + 0x84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); func_0010C6C0(H + 0x94, H, H + 0x84);
        hit += M32(H + 0x90) != H + 4; bad += M32(H + 0x90) != M32(H + 0x94);
    }
    printf("test_msgfind: %ld look-ups (%ld found), %ld mismatches\n", N, hit, bad);
    return bad != 0;
}
H
N=src/game/asm_c/msg_find_0010C6C0.cpp
$CXX -c -o $T/m.o $T/m.cpp; $CXX -c -o $T/h.o $T/h.cpp; $CXX -o $T/x $T/m.o $T/h.o $N; $T/x
neg() {   # neg NAME SED-EXPR
  sed "$2" $N > $T/mut.cpp; if cmp -s $N $T/mut.cpp; then echo "test_msgfind: negative control ($1) did not apply"; exit 1; fi
  $CXX -o $T/y $T/m.o $T/h.o $T/mut.cpp || exit 1
  rm -f $T/mut.out; if $T/y > $T/mut.out; then echo "test_msgfind: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_msgfind: negative control ($1) did not run"; exit 1; }
  echo "test_msgfind: negative control ($1) FAILs as required"
}
neg "shared start" 's/below < above ? below : above/below < above ? above : below/'
neg "order" 's/if (s\[i\] < k\[i\])/if ((signed char)s[i] < (signed char)k[i])/'
neg "found" 's/same = s\[i\] == k\[i\]; //'
neg "not found" 's/same ? y : map + 4/y/'
