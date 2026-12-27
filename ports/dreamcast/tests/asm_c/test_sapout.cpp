/* harness of test_sapout.sh: a broadphase of random boxes, bodies taken out of its three lists and handles one after the other */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <algorithm>
#include <vector>
typedef uint32_t u32; typedef uint16_t u16; typedef uint64_t u64;
enum { H = 0x30000000, LEN = 0x10000, LIST = H, HND = H + 0x1000, ENDS = H + 0x4000, STEP = 0x2000 };
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define M16(a) (*(u16 *)(uintptr_t)(a))
#define PT(a) ((void *)(uintptr_t)(a))
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
extern "C" { u32 dc_mips_argsp; void mips_trap_insn(void) { exit(4); }
void orig_0060CA10(u32, u32, u32); void orig_0060CCC0(u32, u32, u32, u32); void func_0060CA10(u32, u32, u32); void func_0060CCC0(u32, u32, u32, u32); }
static const int LO[3] = {8, 0, 2}, HI[3] = {10, 4, 6};
int main(int, char **v) {
    mmap(PT(H), LEN, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    static unsigned char m0[LEN], m1[LEN]; long bad = 0, outs = 0, wrong = 0; const long n = atol(v[1]);
    for (long it = 0; it < n; it++) {
        for (u32 a = H; a < H + LEN; a += 4) M32(a) = rnd();
        u32 b = 1 + (rnd() % 8 ? rnd() % 40 : rnd() % 700); const u32 off = 4 * (rnd() % 8), hn = HND + 4 * (rnd() % 8);
        for (int k = 0; k < 3; k++) {   /* handle 0 owns the end marks, as in the game */
            std::vector<std::pair<u32, u32>> e;
            for (u32 i = 1; i < b; i++) { u32 p = rnd() % 65000, q = p + rnd() % 500; e.push_back({p << 12 | rnd() % 4096, i << 1}); e.push_back({q << 12 | 4095, i << 1 | 1}); }
            std::sort(e.begin(), e.end()); const u32 L = LIST + 12 * k, d = ENDS + STEP * k + off; M32(L) = d; M32(L + 4) = 2 * b;
            M32(d) = 0; M32(d + 4 * (2 * b - 1)) = 0xFFFF; M16(hn + LO[k]) = 0; M16(hn + HI[k]) = 2 * b - 1;
            for (u32 j = 0; j < e.size(); j++) { M32(d + 4 + 4 * j) = (e[j].first >> 12) | (e[j].second >> 1) << 16; M16(hn + 16 * (e[j].second >> 1) + (e[j].second & 1 ? HI[k] : LO[k])) = j + 1; }
        }
        for (int r = rnd() % 4 + 1; r-- && b > 1;) {
            const u32 id = 1 + rnd() % (b - 1), g = hn + 16 * id; memcpy(m0, PT(H), LEN);
            for (int k = 0; k < 3; k++) orig_0060CA10(LIST + 12 * k, M16(g + LO[k]), M16(g + HI[k])); orig_0060CCC0(LIST, hn, b, g); memcpy(m1, PT(H), LEN); memcpy(PT(H), m0, LEN);
            for (int k = 0; k < 3; k++) func_0060CA10(LIST + 12 * k, M16(g + LO[k]), M16(g + HI[k])); func_0060CCC0(LIST, hn, b, g);
            outs++; if (memcmp(m1, PT(H), LEN)) { u32 k = 0; while (m1[k] == ((unsigned char *)PT(H))[k]) k++; if (bad++ < 5) printf("case %ld: %u bodies, out %u, first other byte +%x\n", it, b, id, k); }
            /* the last handle takes the place, as 0x60D930 does; then every index must point at its entry */
            b--; if (id < b) { memcpy(PT(g), PT(hn + 16 * b), 16); for (int k = 0; k < 3; k++) { const u32 d = M32(LIST + 12 * k); M16(d + 4 * M16(g + LO[k]) + 2) = id; M16(d + 4 * M16(g + HI[k]) + 2) = id; } }
            for (u32 i = 1; i < b; i++) for (int k = 0; k < 3; k++) { const u32 d = M32(LIST + 12 * k); wrong += M16(d + 4 * M16(hn + 16 * i + LO[k]) + 2) != i || M16(d + 4 * M16(hn + 16 * i + HI[k]) + 2) != i; }
        }
    }
    printf("test_sapout: %ld bodies taken out, %ld differ, %ld index faults\n", outs, bad, wrong); return bad || wrong;
}
