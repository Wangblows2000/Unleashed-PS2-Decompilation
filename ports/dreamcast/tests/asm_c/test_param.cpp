/* Host part of tests/asm_c/test_param.sh: random parameter sets (1-5 levels, search trees with equal and absent keys, factors that are
 * absent, -1, present or not a float) looked up by the original and the native; compared: result, both outputs, the sets' memory. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define FA (u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32)
#define F0 0, 0, 0, 0, 0, 0, 0, 0
#define HEAP 0x00900000u
#define HSZ 0x00100000u
#define OUT 0x00A00000u
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 st[1 << 20] __attribute__((aligned(16))); u32 sp;
u8 *h_frame(unsigned n) { sp = (sp + n + 15) & ~15u; if (sp > sizeof st) abort(); return st + sizeof st - sp; }
u32 func_00681230 FA { return 0; }
u32 func_000D15C0 FA { return 0; }
u32 func_00192690 FA; u32 orig_00167510 FA; f32 orig_00167660 FA;
static u32 other(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return 0x007A6000u; }
static void *res(u32 a) { return a == 0x192690u ? (void *)func_00192690 : a == 0x111111u ? (void *)other : (abort(), (void *)0); }
void *mips_resolve(u32 a) { return res(a); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return res(a); }
u32 func_00167510(u32, u32, u32, u32); f32 func_00167660(u32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 bump;
static u32 alloc(u32 n) { u32 p = bump; bump += (n + 15) & ~15u; if (bump > HEAP + HSZ) abort(); memset((void *)(uintptr_t)p, 0, n); return p; }
static u32 holder(int flt) { u32 h = alloc(8); M32(h) = flt ? 0x84C4A0u : 0x84D000u; f32 f = (int)(rnd() % 2001 - 1000) / 64.0f; memcpy((void *)(uintptr_t)(h + 4), &f, 4); return h; }
static void ins(u32 hdr, u32 key, u32 val) {
    u32 z = alloc(0x20), s = hdr; M32(z + 0xC) = key; M32(z + 0x10) = val;
    while (M32(s)) { u32 p = M32(s); s = key < M32(p + 0xC) || (key == M32(p + 0xC) && (rnd() & 1)) ? p : p + 4; }
    M32(s) = z;
}
static u8 snap[HSZ], after[HSZ];
int main() {
    if (mmap((void *)0x00700000, 0x00A00000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)0x00700000) return 2;
    strcpy((char *)0x7AD680, "float"); M32(0x7AD688) = 0x7AD680; strcpy((char *)0x7A6010, "void"); M32(0x7A6000) = 0x7A6010;
    M32(0x84C4AC) = 0x192690; M32(0x84D00C) = 0x111111;
    long bad = 0, n = 0, found = 0, scaled = 0, casts = 0;
    for (int r = 0; r < 600; r++) {
        bump = HEAP; const u32 uni = 6 + rnd() % 60; u32 set[5], o = 0; const int lv = 1 + rnd() % 5;
        for (int l = 0; l < lv; l++) {
            const u32 p = o; set[l] = o = alloc(0x40); M32(o + 0x20) = p;
            for (int k = rnd() % 30; k; k--) ins(o + 4, rnd() % uni, holder(1));
            for (int k = rnd() % 30; k; k--) ins(o + 0x14, rnd() % uni, rnd() % 6 ? rnd() % (uni + 3) : ~0u);
        }
        const u32 hn = bump - HEAP; memcpy(snap, (void *)HEAP, hn);
        for (int q = 0; q < 200; q++) {
            u32 s = set[rnd() % lv], key = rnd() % (uni + 2), out[2][3];
            for (int v = 0; v < 2; v++) {
                sp = 0; M32(OUT) = 0x1234; M32(OUT + 4) = 0x5678;
                out[v][2] = v ? func_00167510(s, OUT, OUT + 4, key) : orig_00167510(s, OUT, OUT + 4, key, 0, 0, 0, 0, F0);
                out[v][0] = M32(OUT); out[v][1] = M32(OUT + 4);
                if (memcmp(snap, (void *)HEAP, hn)) bad++, memcpy((void *)HEAP, snap, hn);
            }
            n++; found += out[1][2]; scaled += out[1][2] && out[1][1] != 0x3F800000u;
            if (memcmp(out[0], out[1], 12) && bad++ < 5) printf("mismatch key %u: %x %x %u / %x %x %u\n", key, out[0][0], out[0][1], out[0][2], out[1][0], out[1][1], out[1][2]);
        }
    }
    for (int i = 0; i < 1000; i++) {   /* the value itself; another type and an empty one: not the bits behind the holder's table */
        bump = HEAP; const u32 any = alloc(4), k = rnd() % 3; M32(any) = k == 2 ? 0 : holder(k == 0); sp = 0;
        const f32 g = func_00167660(any), w = k ? 0.0f : orig_00167660(any, 0, 0, 0, 0, 0, 0, 0, F0);
        casts++; if (memcmp(&g, &w, 4) && bad++ < 8) printf("cast %u: %g %g\n", k, g, w);
    }
    printf("test_param: %ld lookups, %ld found, %ld with a factor, %ld values: %s (%ld differences)\n", n, found, scaled, casts, bad ? "FAIL" : "PASS", bad);
    return bad || found < n / 4 || scaled < n / 20;
}
