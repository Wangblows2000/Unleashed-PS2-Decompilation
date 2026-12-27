/* Host part of tests/asm_c/test_textline.sh: text lines (func_0034CDA0 with all it calls), original against native.  The packets
 * differ (one for a line instead of one a glyph), so what the GS draws from them is compared: every quad with its PRIM, its
 * vertices and all registers set at that time, in order, and the packets the texture swap sends between them; and all memory
 * outside of the packet buffer, tags, channel and the open packet's two pointers. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define M16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define LO 0x00760000u
#define SZ 0x00160000u
#define CTXA 0x00796000u
#define FONT 0x00797000u
#define SWAP 0x00797800u
#define LINE 0x00798000u
#define GLY 0x00799000u
#define CHR 0x0079D000u
#define TAGS 0x007A0000u
#define PKT 0x007B0000u
#define PSZ 0x40000u
static u32 swaps, calls;
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) h_sp = (n + 15) & ~15u; return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *f, u32 a) { printf("bad jump %s %x\n", f, a); abort(); }
void mips_trap_insn(const char *, const char *) { abort(); }
void dc_mips_cache_line(u32) {}
typedef struct { volatile u32 key; void *volatile fn; } dc_ic_t;
dc_ic_t dc_rmemo[1024];
void *mips_resolve(u32 a) { return (void *)(uintptr_t)a; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return (void *)(uintptr_t)a; }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
u32 func_0034CDA0(FA); u32 __wrap_func_0034CDA0(u32, u32, f32, f32);
u32 func_005371A0(FA); u32 func_00537B60(FA);
#define Z12 0, 0, 0, 0, 0, 0, 0, 0
/* texture swap: as the original's outer part; a real change sends a packet (a marker in register 0x3F) */
u32 func_00509500(u32 s, u32 k, u32 i) {
    calls++;
    const u32 key = M32(k);
    if (!key || !M32(s + 0x14)) return ~0u;
    if (M32(s + 0xC) == key && M32(s + 0x10) == i) return 1;
    M32(s + 0xC) = key; M32(s + 0x10) = i; swaps++;
    const u32 d = func_005371A0(0, 0, 0, 0, 0, 0, 0, 0, Z12);
    M32(d) = 0x8001; M32(d + 4) = 0x10000000; M32(d + 8) = 0xE; M32(d + 12) = 0;
    M32(d + 16) = swaps; M32(d + 20) = i; M32(d + 24) = 0x3F; M32(d + 28) = 0;
    func_00537B60(M32(0x00873F48u), d + 32, 0, 0, 0, 0, 0, 0, Z12);
    M32(M32(s + 0x20) + 0) = i;                   /* the entry's value: 005096A0's answer */
    return 1;
}
u32 func_005096A0(u32 s, u32 k) { return M32(k) ? 0x00794000u + 0x40 * (M32(M32(s + 0x20)) & 1) : 0; }
void CTextureSwap_Construct(u32) { abort(); }
u32 func_00539F80(u32, u32, u32) { abort(); }
u32 func_00537AE0(u32, u32, u32) { return 3; }
u32 callback(FA) { return M32(a0) & 0x50 ? 2 : 1; }
f32 func_0067AFC8(f32 a) { return sinf(a); }
f32 func_0067B2A0(f32 a) { return cosf(a); }
u32 func_00517E30(u32 d, u32 s) { for (int i = 0; i < 3; i++) MF(d + 4 * i) = MF(s + 4 * i); return d; }
u32 func_000ED2F0(u32 d, u32 a, u32 b) { for (int i = 0; i < 3; i++) MF(d + 4 * i) = MF(a + 4 * i) - MF(b + 4 * i); return d; }
u32 func_001F97A0(u32 d, u32 s) { for (int i = 0; i < 3; i++) M32(d + 4 * i) = M32(s + 4 * i); return d; }
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(void) { return (f32)(int)(rnd() % 6400) / 10.0f; }
typedef std::vector<u32> V;
static u32 packets, quads;
static int decode(V &out) {                      /* the chain's packets -> what is drawn */
    static u32 reg[256][2]; memset(reg, 0xEE, sizeof reg);
    const u32 c = CTXA + 64 * M16(CTXA + 4), te = M32(c + 0x24); packets = quads = 0;
    for (u32 t = TAGS; t < te; t += 16) {
        u32 n = M32(t) & 0xFFFF, p = (M32(t + 4) & 0x0FFFFFFF) | 0x30000000u; const u32 e = p + 16 * n; int eop = 0;
        packets++;
        while (p < e) {
            const u32 nl = M32(p) & 0x7FFF, hi = M32(p + 4), nr = hi >> 28; if (eop) return 1;
            eop = M32(p) >> 15 & 1;
            if (M32(p + 8) == 0xE && nr == 1) {
                p += 16;
                for (u32 i = 0; i < nl; i++, p += 16) {
                    const u32 r = M32(p + 8); if (r > 255) return 2;
                    reg[r][0] = M32(p); reg[r][1] = M32(p + 4);
                    if (r == 0x3F) { out.push_back(0x3F3F3F3F); out.push_back((u32)M32(p)); out.push_back((u32)M32(p + 4)); }
                }
            } else if (M32(p + 8) == 0x412 && nr == 3) {
                quads++; out.push_back(hi); out.push_back(nl);
                for (u32 r = 0; r < 256; r++) if (reg[r][0] != 0xEEEEEEEEu && r != 0x3F) { out.push_back(r); out.push_back(reg[r][0]); out.push_back(reg[r][1]); }
                p += 16;
                for (u32 i = 0; i < 3 * nl; i++, p += 16) for (int k = 0; k < 4; k++) if (i % 3 || k < 3) out.push_back((u32)M32(p + 4 * k));
            } else return 3;
        }
        if (p != e || !eop) return 4;
    }
    return 0;
}
static u8 s0[SZ], s1[SZ], s2[SZ];
static int skip(u32 a) {
    return (a >= 0x0089CC80u && a < 0x0089CD20u) || (a >= TAGS && a < PKT + PSZ) || (a >= CTXA && a < CTXA + 0x200) || a == 0x00873DD0u || a == 0x00873DD4u
        || a == 0x00873E04u;   /* 00525760's register count: set to 0 there first, nothing else in the program reads it */
}
static void glyph(u32 g, int ruby, f32 turn) {
    *(volatile u8 *)(uintptr_t)g = rnd() % 10 ? 1 : rnd() % 3;
    MF(g + 4) = rnd() % 24 ? 0 : turn; MF(g + 8) = rnd() % 3 ? 1.0f : 0.25f + (rnd() % 8) / 5.0f;
    M32(g + 0xC) = rnd(); M32(g + 0x10) = rnd() % 12 ? 10 + rnd() % 64 : 0;
    MF(g + 0x14) = (rnd() % 400) / 13.0f; MF(g + 0x18) = (rnd() % 400) / 13.0f; MF(g + 0x1C) = (rnd() % 30) / 7.0f - 1;
    M32(g + 0x24) = M32(g + 0x2C) = 0;
    if (!ruby && rnd() % 5 == 0) { M32(g + 0x24) = rnd() % 4; M32(g + 0x2C) = rnd() % 4 ? 1 : -1; }
}
static void state(void) {
    memset((void *)(uintptr_t)LO, 0, SZ); memset((void *)(uintptr_t)(PKT + 0x30000000u), 0, PSZ);
    M32(0x00815CA0u) = 0; M32(0x00873D88u) = 0x00794000u;
    for (u32 i = 0; i < 4; i++) M32(0x00794004u + 0x40 * i) = 0x00794100u + 0x300 * i;
    for (u32 k = 0; k < 0xC00; k += 4) M32(0x00794100u + k) = rnd();
    const u32 ch = rnd() % 3, c = CTXA + 64 * ch;
    M32(0x00873F48u) = CTXA; M16(CTXA + 4) = ch; M32(c + 0x24) = TAGS; M32(c + 0x2C) = PKT;
    for (u32 k = 0; k < 16; k += 4) MF(0x0089C7B0u + k) = k & 4 ? 16.0f * (1 + rnd() % 3) : 27648.0f + rnd() % 4096;
    for (u32 k = 0; k < 32; k += 4) MF(0x008A4330u + k) = (f32)(int)(rnd() % 65536) + 0.25f;
    M32(0x008728ACu) = 0; for (u32 k = 0; k < 0x30; k += 4) M32(0x00768C80u + k) = rnd();
    M32(0x00768C84u) = rnd() % 4; M32(0x00873CD0u) = rnd() & 1;
    if (rnd() % 12 == 0) M32(0x00873D48u) = (u32)(uintptr_t)callback;
    /* swap object, font, characters */
    M32(0x00873C08u) = SWAP; M32(SWAP + 0x14) = rnd() % 6 != 0; M32(SWAP + 0x20) = SWAP + 0x40; M32(SWAP + 0xC) = rnd() % 3; M32(SWAP + 0x10) = rnd() % 3;
    for (u32 i = 0; i < 64; i++) {
        const u32 q = CHR + 0x20 * i; M32(CHR + 0x1000 + 8 * i) = q; M32(q) = rnd() % 8 ? 0 : rnd() % 3;
        for (u32 k = 4; k < 0x14; k += 4) MF(q + k) = (rnd() % 256) / 256.0f;
    }
    for (u32 i = 0; i < 3; i++) {
        const u32 x = CHR + 0x1400 + 0x40 * i; M32(CHR + 0x1300 + 8 * i) = x;
        M32(x + 0x38) = rnd() % 24 ? 1u << (rnd() % 10) : rnd() % 3 ? rnd() % 700 : rnd() % 2 ? 0 : 0x80000005u; M32(x + 0x3C) = rnd() % 24 ? 1u << (rnd() % 10) : rnd() % 700;
    }
}
static void change(void) {
    M32(FONT + 0x48) = CHR + 0x1300; M32(FONT + 0x54) = CHR + 0x1000; M32(FONT + 0xB8) = 3; M32(FONT + 0xBC) = FONT + 0x100; M32(FONT + 0xA0) = rnd() % 3;
    M32(FONT + 0x60) = 0x00794000u + 0x40 * (rnd() % 3); if (rnd() % 3 == 0) M32(FONT + 0x64) = rnd() % 3;
    MF(FONT + 0x98) = rnd() % 4 ? 1.0f : (rnd() % 300) / 200.0f - 0.2f;
    for (u32 i = 0; i < 3; i++) {
        const u32 s = FONT + 0x100 + 0x50 * i;
        M32(s + 4) = rnd() % 4; for (u32 k = 0x18; k < 0x28; k += 4) MF(s + k) = rf(); MF(s + 0x28) = rnd() % 12 ? 0 : 0.7f;
        MF(s + 0x3C) = rnd() % 3 ? -1.0f - rnd() % 5 : (rnd() % 100) / 100.0f;
    }
    if (rnd() % 4 == 0) MF(0x008A4330u + 4 * (rnd() % 8)) = (f32)(int)(rnd() % 100000);
    M32(0x008728A8u) = rnd(); M32(0x008728B0u) = rnd(); M32(0x00873DA8u) = rnd() & 5; M32(0x00873D94u) = rnd() & 1;
    M32(LINE) = rnd() % 4; M32(LINE + 4) = rnd() % 4; M32(LINE + 0x14) = GLY; MF(LINE + 0x20) = rf(); MF(LINE + 0x38) = rf() / 40;
    const u32 n = rnd() % 24; M32(LINE + 0x10) = n;
    for (u32 i = 0; i < n; i++) { glyph(GLY + 0x30 * i, 0, 0.3f); M32(GLY + 0x30 * i + 0x28) = GLY + 0x1000 + 0x100 * i; for (u32 j = 0; j < 4; j++) glyph(GLY + 0x1000 + 0x100 * i + 0x30 * j, 1, 0.2f); }
}
int main(void) {
    if (mmap((void *)(uintptr_t)LO, SZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) { printf("map\n"); return 2; }
    if (mmap((void *)(uintptr_t)(LO + 0x30000000u), SZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { printf("map 2\n"); return 2; }
    void *const lo = (void *)(uintptr_t)LO; long bad = 0, lines = 0, q = 0, pa = 0, pn = 0, sw = 0;
    for (u32 seed = 1; seed <= 4000 && bad < 4; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull; rnd(); state();
        static u32 kept[2];
        for (int w = 0; w < 6 && bad < 4; w++, lines++) {
            change();
            const f32 x = rf(), y = rf(); const u32 c = CTXA + 64 * M16(CTXA + 4); (void)kept;
            M32(c + 0x24) = TAGS; M32(c + 0x2C) = PKT + 64 * (rnd() % 8);      /* an empty buffer for every line */
            V a, b; const u32 sw0 = swaps;
            memcpy(s0, lo, SZ);
            h_sp = 0; func_0034CDA0(LINE, FONT, 0, 0, 0, 0, 0, 0, x, y, 0, 0, 0, 0, 0, 0);
            const int da = decode(a); const u32 qa = quads; pa += packets; memcpy(s1, lo, SZ); const u32 sa = swaps;
            memcpy(lo, s0, SZ); swaps = sw0;
            h_sp = 0; __wrap_func_0034CDA0(LINE, FONT, x, y);
            const int db = decode(b); pn += packets; q += qa; sw += sa - sw0; memcpy(s2, lo, SZ);
            u32 k = 0; for (; k < SZ; k += 4) if (memcmp(s1 + k, s2 + k, 4) && !skip(LO + k)) break;
            if (da || db || a != b || swaps != sa || k < SZ) {
                printf("test_textline: seed %u line %d: decode %d/%d, %u/%u quads, %s, swaps %u/%u, memory %08x\n", seed, w, da, db, qa, quads, a == b ? "same" : "OTHER PICTURE", sa, swaps, k < SZ ? LO + k : 0); bad++;
            }
        }
    }
    printf("test_textline: %ld lines, %ld quads, %ld swaps, packets %ld -> %ld, %ld different: %s\n", lines, q, sw, pa, pn, bad, bad ? "FAIL" : "PASS");
    return bad != 0 || q < 100000 || sw < 1000 || pn * 3 > pa;
}
