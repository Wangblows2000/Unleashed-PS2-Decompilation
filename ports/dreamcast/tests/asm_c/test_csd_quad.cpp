/* Host part of tests/asm_c/test_csd_node.sh, second program: src/game/asm_c/csd_quad_0028AA10.cpp (as nat_0028AA10)
 * against the decomp units it folds (func_0028AA10, 0028C280, family leaves 0028F6D0 / F710 / F730 / F7B0), same
 * freestanding -m32 set-up as test_csd_node.cpp. 0028BCD0 is a stub (logs its pointers, writes sx / sy from a set).
 * Inputs: 0..3 quads, 20- and 12-byte vertices, destination = source, = source + one vertex (overlap) or apart,
 * scene count <= 0 / > 0, floats from a set (aspect 0 included: inf / NaN results compare as bits). */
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
extern "C" { void func_0028AA10(u32, u32, u32); void nat_0028AA10(u32, u32, u32); }
static u32 logw[64]; static int nlog; static u32 rs = 777;
static u32 rnd(void) { rs = rs * 1664525u + 1013904223u; return rs >> 8; }
static const f32 FV[] = {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, 2.0f, 1.3333f, 640.0f, 448.0f, 0.75f, -3.25f, 90.0f, 45.0f, 1e-3f, 123.456f, 7.0f};
static f32 rf(void) { return rnd() % 5 ? FV[rnd() % 16] : (f32)((s32)(rnd() % 20001) - 10000) / 64.0f; }
static f32 gsx, gsy;
extern "C" void func_0028BCD0(u32 a, u32 b, u32 p, u32 q) { if (nlog < 60) { logw[nlog++] = W32(a); logw[nlog++] = W32(b); logw[nlog++] = p; logw[nlog++] = q; } WF(a) = gsx; WF(b) = gsy; }
#define SPR (HEAP + 0x000u)
#define SCN (HEAP + 0x100u)
#define VA  (HEAP + 0x200u)
#define VB  (HEAP + 0x400u)
extern "C" __attribute__((force_align_arg_pointer)) void _start(void) {
    if ((uintptr_t)ps2img != WLO) { outs("test_csd_quad: image not at 0x00800000\n"); sc3(1, 2, 0, 0); }
    static u8 init[HSZ], ra[HSZ]; static u32 la[64];
    long n = 0, bad = 0, verts = 0;
    for (int it = 0; it < 120000; it++) {
        for (u32 a = HEAP; a < HEAP + HSZ; a += 4) WF(a) = rf();
        int st = rnd() & 1, nq = rnd() % 4;
        W32(SPR + 0x88) = nq; W32(SPR + 0x94) = st ? 1 + rnd() % 3 : 0;
        u32 src = VA, dst = rnd() % 3 == 0 ? VA : rnd() % 3 == 0 ? VA + (st ? 20 : 12) : VB;
        W32(SPR + 0x8C) = src; W32(SPR + 0x90) = dst;
        W32(SCN) = (s32)(rnd() % 3) - 1; WF(SCN + 0x40) = rnd() % 8 ? FV[2 + rnd() % 14] : rf();
        WF(0x8813C0) = rf(); WF(0x8813C4) = rf(); WF(0x8813D0) = rf(); WF(0x8813D4) = rf(); WF(0x8813F8) = rnd() % 8 ? FV[2 + rnd() % 14] : rf();
        gsx = rf(); gsy = rf();
        memcpy(init, (void *)(uintptr_t)HEAP, HSZ);
        nlog = 0; func_0028AA10(SPR, SCN, 0x00890700u);
        memcpy(ra, (void *)(uintptr_t)HEAP, HSZ); int na = nlog; memcpy(la, logw, sizeof la);
        memcpy((void *)(uintptr_t)HEAP, init, HSZ);
        nlog = 0; nat_0028AA10(SPR, SCN, 0x00890700u);
        n++; verts += 4 * nq;
        if (na != nlog || memcmp(la, logw, sizeof(u32) * na) || memcmp(ra, (void *)(uintptr_t)HEAP, HSZ)) {
            if (bad++ < 5) { outs("MISMATCH it "); outn(it); outs(" quads "); outn(nq); outs(" stride20 "); outn(st); outs("\n"); }
        }
    }
    outs("test_csd_quad: "); outn(n); outs(" cases, "); outn(verts); outs(" vertices, "); outn(bad); outs(" mismatches\n");
    sc3(1, bad != 0, 0, 0);
}
