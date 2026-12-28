#!/bin/sh
# Host equality run of the numbered HUD pictures 0x003B1A00, 0x003B8EF0 and 0x003B4E00 (src/game/asm_c/hud_*.cpp) against the translated originals; what they
# ask and do is recorded with the names' text. usage (from ports/dreamcast): sh tests/asm_c/test_hudname.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hudname: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_hudname.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
L="003B1A00 003B8EF0 003B4E00 0010D330 001ED7D0"; A=src/game/asm_c/hud_action_003B1A00.cpp P=src/game/asm_c/hud_pause_003B8EF0.cpp G=src/game/asm_c/hud_boost_003B4E00.cpp
CXX="g++ -include stdint.h -Isrc/game/asm_c -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
{ echo "func_003B1A00 1 0 0 -"; echo "func_003B8EF0 1 0 0 -"; echo "func_003B4E00 1 0 0 -"; echo "func_003B4B80 1 0 0 -"; echo "func_00445700 1 0 0 -"; echo "func_003B4C50 1 0 0 -"; echo "func_0010D330 1 0 0 -"; echo "func_001ED7D0 3 0 0 -"; echo "func_00324B20 1 0 0 -"
  echo "func_002194A0 5 0 0 -"; echo "func_00286430 2 0 0 -"; echo "func_002173B0 2 0 0 -"; echo "func_00217440 3 0 0 -"; echo "func_002178B0 2 0 0 -"
  echo "func_000DCC90 2 0 0 -"; echo "func_00312420 2 0 0 -"; echo "func_000D2760 2 0 0 -"; } > $T/masks.txt
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <initializer_list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define H 0x30000000u
static char rec[65536]; static u32 nr; static u64 seed;
static u32 say(const char *f, u32 a, const char *s, u32 b, int odds) {   /* the answer hangs on the question and its number only */
    nr += snprintf(rec + nr, sizeof rec - nr, "%s %x %s %x\n", f, a, s, b);
    seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return (u32)(seed >> 20) % 100 < (u32)odds;
}
static char heap[8][64]; static int nh;
extern "C" {
u32 dc_mips_argsp; void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
u32 func_000DCC90(u32 o, u32 s) { char *p = heap[nh++ & 7]; strcpy(p, (char *)PT(s)); const u32 n = strlen(p);   /* a string object: short inside, long outside */
    if (n < 11) { *(uint8_t *)PT(o) = n << 1; memcpy(PT(o + 1), p, n + 1); } else { W(o) = 33; W(o + 4) = n; W(o + 8) = (u32)(uintptr_t)p; } return o; }
u32 func_00312420(u32 o, u32 c) { if (!(W(o) & 1)) abort(); char *p = (char *)PT(W(o + 8)); p[W(o + 4)] = c; p[++W(o + 4)] = 0; return 0; }
u32 func_000D2760(u32 o, u32) { if (W(o) & 1) memset(PT(W(o + 8)), 0x5A, 8); return 0; }
u32 func_00324B20(u32 a) { return say("off", a, "", 0, 10); }
u32 func_002173B0(u32 p, u32 k) { return say("shown", p, (char *)PT(k), 0, 60); }
u32 func_00217440(u32 p, u32 k, u32 x) { return say("motion", p, (char *)PT(k), x, 40); }
u32 func_002178B0(u32 p, u32 k) { say("stop", p, (char *)PT(k), 0, 0); if (seed & 1) W(H + 0x874) ^= 0x100; return 0; }
u32 func_002194A0(u32 o, u32 p, u32 k, u32 x, u32 t) { say("play", p, (char *)PT(k), x + t, 0); W(o) = 1; W(o + 4) = (u32)seed; return o; }
u32 func_00286430(u32 o, u32 a) { return say("drop", W(o), "", W(o + 4) ^ a, 0); }
u32 func_003B4B80(u32 h) { return W(h + 0xB08); }
u32 func_00445700(u32 h) { return say("more", h, "", W(h + 0xB04), 0); }
u32 func_003B4C50(u32 h) { return say("cells", h, "", W(h + 0xB04), 0); }
u32 orig_003B4E00(u32), func_003B4E00(u32), orig_003B1A00(u32), func_003B1A00(u32), orig_003B8EF0(u32), func_003B8EF0(u32);
}
int main(int c, char **v) {
    if (mmap(PT(H), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 a : {0x7EF000u, 0x7F0000u, 0x7F1000u, 0x872000u, 0x87F000u}) if (mmap(PT(a), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    strcpy((char *)PT(0x7F0668), "ef_boost_cell0"); strcpy((char *)PT(0x7EFF30), "athletic_action_0"); strcpy((char *)PT(0x7F18F0), "so_pause_index0"); strcpy((char *)PT(0x7F18B0), "BG_effect"); strcpy((char *)PT(0x7F1870), "cp_so_pause_mf");
    W(0x877F70 - 0x5028) = H + 0x100;
    u64 r = 0x9E3779B97F4A7C15ull; static char r1[65536]; const long N = atol(v[1]); long bad = 0, asked = 0;
    for (long i = 0; i < N && bad < 3; i++) {
        r = r * 0x5851F42D4C957F2Dull + 0x14057B7EF767814Full; W(H + 0x874) = H + 0x40; *(volatile uint8_t *)PT(H + 0xB88) = r >> 40 & 1;
        W(0x87F7B0 + 0x18) = r >> 41 & 1 ? 5 : 1; W(H + 0x100 + 0xC0) = r >> 42 & 1; W(H + 0x198) = r >> 43 & 1; W(H + 0x1A4) = r >> 44 & 1;
        for (int s = 0; s < 2; s++) { nr = 0; seed = r | 1; W(H + 0x874) = H + 0x40; W(H + 0x86C) = H + 0x44; W(H + 0xAFC) = r >> 45 & 7; W(H + 0xB04) = r >> 48 & 3; W(H + 0xB08) = r >> 50 & 3; if (i % 3 == 2) { s ? func_003B4E00(H) : orig_003B4E00(H); say("full", W(H + 0xB04), "", 0, 0); } else if (i % 3) s ? func_003B1A00(H) : orig_003B1A00(H); else s ? func_003B8EF0(H) : orig_003B8EF0(H); rec[nr] = 0; if (!s) strcpy(r1, rec); }
        asked += nr;
        if (strcmp(r1, rec)) { bad++; printf("FAIL %ld\n--- original\n%s--- native\n%s", i, r1, rec); }
    }
    printf("test_hudname: %ld cases, %ld characters recorded, %ld wrong\n", N, asked, bad); return bad != 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
fix() { sed -e 's/numbered name(/static numbered name(/' -e 's/u32 ref\[2\]/static u32 ref[2]/' $1; }   # addresses of 32 bits for the host
fix $A > $T/a.cpp; fix $P > $T/p.cpp; fix $G > $T/g.cpp
run() { $CXX -o $T/x $T/h.o $T/m_*.o $1 $2 $3 && timeout 100 $T/x $N; }
run $T/a.cpp $T/p.cpp $T/g.cpp
neg() { sed "$3" $T/$2.cpp > $T/n.cpp; cmp -s $T/n.cpp $T/$2.cpp && { echo "test_hudname: negative control ($1) did not apply"; exit 1; }
  O=; for o in a p g; do [ $2 = $o ] || O="$O $T/$o.cpp"; done
  if run $T/n.cpp $O > $T/out 2>&1; then echo "test_hudname: negative control ($1) passed"; exit 1; fi; echo "test_hudname: negative control ($1) FAILs as required"; }
neg "seven numbers" a 's/i < 8/i < 7/'
neg "still open" a 's/if (B(h + 0xB88)) continue;//'
neg "second motion" p 's/0x007F1948, 0x007F1958/0x007F1948, 0/'
neg "last cell" g 's/i < W(h + 0xAFC)/i + 1 < W(h + 0xAFC)/'
neg "boost motion" g 's/if (func_00217440(W(h + 0x86C), k, 0x007F0A48))//'
neg "fewer cells" g 's/if (old < v)//'
neg "level not kept" g 's/W(h + 0xB04) = v;//'
echo "test_hudname: PASS"
