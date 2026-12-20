/* Host part of tests/asm_c/test_csd_node.sh (-m32: PS2 pointers are host pointers): src/game/asm_c/csd_node_0028A380.cpp
 * (as nat_0028A380) against the decomp units it folds (func_0028A380 + 0028D690 / DA40 / D8F0 / D7C0 / DB90 / DD60 and
 * the family leaves 0028DEA0 / D670 / F730 / F7B0), on the same memory image at the PS2 addresses. Out-of-line callees
 * (0028AA10, 0028A8B0, cos 0x67AFC8, sin 0x67B2A0) are stubs that log their arguments and a hash of the image.
 * Inputs: matrix-stack objects from a pool of 6 with p18 / p1C distinct or SHARED blocks (aliasing; null only
 * with the transform part off), source and
 * destination equal or not, every flag combination of attr+0x34 bits 1, 3, 4, 8-11 and node+0x7C bits 16-18, floats
 * from a set with +-0 / denormal-free values, parent null or not. Compared: the whole image, the call log. */
#include <stdint.h>
/* freestanding (the host has no 32-bit libc development files): int 0x80 write / exit, the image is a linker section */
extern "C" {
static long sc3(long n, long a, long b, long c) { long r; __asm__ volatile("int $0x80" : "=a"(r) : "a"(n), "b"(a), "c"(b), "d"(c) : "memory"); return r; }
void *memcpy(void *d, const void *s, unsigned n) { char *p = (char *)d; const char *q = (const char *)s; while (n--) *p++ = *q++; return d; }
void *memmove(void *d, const void *s, unsigned n) { char *p = (char *)d; const char *q = (const char *)s;
    if (p <= q) while (n--) *p++ = *q++; else while (n--) p[n] = q[n]; return d; }
void *memset(void *d, int c, unsigned n) { char *p = (char *)d; while (n--) *p++ = (char)c; return d; }
int memcmp(const void *a, const void *b, unsigned n) { const unsigned char *p = (const unsigned char *)a, *q = (const unsigned char *)b;
    for (; n--; p++, q++) if (*p != *q) return *p - *q; return 0; }
}
static void outs(const char *t) { unsigned n = 0; while (t[n]) n++; sc3(4, 1, (long)t, n); }
static void outn(long v) { char b[24]; int k = 23; b[k] = 0; unsigned long u = v < 0 ? -v : v; do b[--k] = '0' + u % 10; while (u /= 10); if (v < 0) b[--k] = '-'; outs(b + k); }
static void outx(unsigned v) { char b[9]; for (int k = 0; k < 8; k++) b[k] = "0123456789abcdef"[v >> (28 - 4 * k) & 15]; b[8] = 0; outs(b); }
__attribute__((section(".ps2img,\"aw\",@nobits#"))) unsigned char ps2img[0x00100000];
typedef uint8_t u8; typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define WLO 0x00800000u
#define WSZ 0x00100000u
#define HEAP 0x00890000u
#define HSZ 0x800u
#define W32(a) (*(u32 *)(uintptr_t)(a))
#define WF(a) (*(f32 *)(uintptr_t)(a))
extern "C" { void func_0028A380(u32, u32, u32, u32); void nat_0028A380(u32, u32, u32, u32); }
static u32 logw[256]; static int nlog;
static u32 hash(void) { u32 h = 2166136261u; for (u32 a = HEAP; a < HEAP + HSZ; a += 4) h = (h ^ W32(a)) * 16777619u;
    for (u32 a = 0x873160; a < 0x873170; a += 4) h = (h ^ W32(a)) * 16777619u; return h; }
static void lg(u32 w) { if (nlog < 256) logw[nlog++] = w; }
extern "C" void func_0028AA10(u32 s, u32 y, u32 x) { lg(0xAA10); lg(s); lg(y); lg(x); lg(hash()); W32(s + 0x20) ^= 0x01010101u; }
extern "C" void func_0028A8B0(u32 s) { lg(0xA8B0); lg(s); lg(hash()); }
extern "C" f32 func_0067AFC8(f32 r) { u32 u; memcpy(&u, &r, 4); lg(0xAFC8); lg(u); return 1.0f - r * r * 0.5f + r * 0.03125f; }   /* any pure function */
extern "C" f32 func_0067B2A0(f32 r) { u32 u; memcpy(&u, &r, 4); lg(0xB2A0); lg(u); return r - r * r * r * 0.1666f; }
static u32 rs = 12345;
static u32 rnd(void) { rs = rs * 1664525u + 1013904223u; return rs >> 8; }
static const f32 FV[] = {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, 2.0f, 1.3333f, 640.0f, 448.0f, 0.75f, -3.25f, 90.0f, 45.0f, 1e-3f, 123.456f, 7.0f};
static f32 rf(void) { return rnd() % 5 ? FV[rnd() % 16] : (f32)((s32)(rnd() % 20001) - 10000) / 64.0f; }
#define MXP (HEAP + 0x000u)   /* 6 matrix objects, 0x20 each */
#define F6P (HEAP + 0x100u)   /* 8 six-float blocks, 0x18 each */
#define STK (HEAP + 0x200u)
#define ARR (HEAP + 0x220u)
#define NODE (HEAP + 0x300u)
#define PAR (HEAP + 0x400u)
#define ATTR (HEAP + 0x500u)
#define SCN (HEAP + 0x600u)
extern "C" __attribute__((force_align_arg_pointer)) void _start(void) {
    if ((uintptr_t)ps2img != WLO) { outs("test_csd_node: image not at 0x00800000\n"); sc3(1, 2, 0, 0); }
    static u8 init[HSZ], ra[HSZ]; static u32 la[256], g0[4], ga[4];
    long n = 0, bad = 0, calls = 0;
    for (int it = 0; it < 60000; it++) {
        for (u32 a = HEAP; a < HEAP + HSZ; a += 4) W32(a) = rnd() * 2654435761u;
        for (u32 a = F6P; a < F6P + 8 * 0x18; a += 4) WF(a) = rf();
        int h18 = rnd() % 4 != 0, h1c = rnd() % 4 != 0;   /* per case: every object has the block or none (the leaves read the source's when the destination has one) */
        for (int k = 0; k < 6; k++) {
            u32 m = MXP + 0x20 * k;
            for (int j = 0; j < 6; j++) WF(m + 4 * j) = rf();
            W32(m + 0x18) = h18 ? F6P + 0x18 * (rnd() % 8) : 0;
            W32(m + 0x1C) = h1c ? F6P + 0x18 * (rnd() % 8) : 0;
        }
        int cnt = 1 + rnd() % 4;
        W32(STK + 4) = cnt; W32(STK + 8) = ARR;
        for (int k = 0; k < 4; k++) W32(ARR + 4 * k) = MXP + 0x20 * (rnd() % 6);
        u32 top = W32(ARR + 4 * (cnt - 1));
        /* 0028A380 dereferences top->p18 / p1C unconditionally: the game's stack entries carry both */
        W32(0x873164) = STK;
        W32(0x873168) = MXP + 0x20 * (rnd() % 6);
        W32(0x87316C) = rnd() % 3 ? MXP + 0x20 * (rnd() % 6) : W32(0x873168);
        if (rnd() % 3 == 0) W32(0x87316C) = top;
        WF(0x8813C0) = rf(); WF(0x8813C4) = rf(); WF(0x8813F8) = rf();
        for (u32 o = 0x2C; o <= 0x3C; o += 4) WF(NODE + o) = rf();
        W32(NODE + 0x7C) = (rnd() & 0xFFF8FFFFu) | (rnd() % 8) << 16;
        if (!h18 || !h1c) W32(NODE + 0x7C) &= ~0x10000u;   /* the transform part dereferences top->p18 / p1C unconditionally */
        W32(ATTR + 0x34) = (rnd() & ~0xF1Au) | (rnd() & 0xF1Au);
        W32(SCN) = (s32)(rnd() % 3) - 1; WF(SCN + 0x40) = rnd() % 6 ? FV[2 + rnd() % 14] : rf();
        u32 par = rnd() % 3 ? PAR : 0;
        memcpy(init, (void *)(uintptr_t)HEAP, HSZ); memcpy(g0, (void *)(uintptr_t)0x873160, 16);
        nlog = 0; func_0028A380(NODE, ATTR, par, SCN);
        memcpy(ra, (void *)(uintptr_t)HEAP, HSZ); memcpy(ga, (void *)(uintptr_t)0x873160, 16); int na = nlog; memcpy(la, logw, sizeof la);
        memcpy((void *)(uintptr_t)HEAP, init, HSZ); memcpy((void *)(uintptr_t)0x873160, g0, 16);
        nlog = 0; nat_0028A380(NODE, ATTR, par, SCN);
        n++; calls += na;
        if (na != nlog || memcmp(la, logw, sizeof(u32) * na) || memcmp(ra, (void *)(uintptr_t)HEAP, HSZ) || memcmp(ga, (void *)(uintptr_t)0x873160, 16)) {
            if (bad++ < 5) { outs("MISMATCH it "); outn(it); outs(": log words "); outn(na); outs(" / "); outn(nlog); outs(", attr "); outx(((u32 *)(init + 0x534))[0]); outs(" node "); outx(((u32 *)(init + 0x37C))[0]); outs("\n"); }
        }
    }
    outs("test_csd_node: "); outn(n); outs(" cases, "); outn(calls); outs(" log words, "); outn(bad); outs(" mismatches\n");
    sc3(1, bad != 0, 0, 0);
}
