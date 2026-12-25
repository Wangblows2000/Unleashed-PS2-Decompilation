/* The assembly kernels against the C form of the same file: this program is built twice, for the SH-4 (run by sh4run) and for the host
 * (the C form, which the th-* tests compare with the translated originals), and prints a line per block of cases: the outputs must be the same.
 * The host rounds denormals to zero as the SH-4 does (MXCSR DAZ, FTZ); every NaN counts as one value.   sh tests/sh4/kern.sh */
#include <stdint.h>
#include <string.h>
#ifndef DS_FILE   /* kern.sh: a file with a fault put in */
#define DS_FILE "../../src/platform/dc_drawsub.c"
#endif
#include DS_FILE
#ifndef MC_FILE
#define MC_FILE "../../src/platform/dc_meshcull.c"
#endif
#define func_005165D0 other_005165D0
#include MC_FILE
#undef func_005165D0
#ifdef __sh__
static void ch(int c) { register int r4 __asm__("r4") = c; __asm__ __volatile__("trapa #0" : : "r"(r4) : "memory"); }
static void done(void) { register int r4 __asm__("r4") = 0; __asm__ __volatile__("trapa #1" : : "r"(r4)); }
void *memcpy(void *d, const void *s, size_t n) { uint8_t *a = d; const uint8_t *b = s; while (n--) { *a++ = *b++; __asm__ __volatile__(""); } return d; }
void *memset(void *d, int c, size_t n) { uint8_t *a = d; while (n--) { *a++ = c; __asm__ __volatile__(""); } return d; }
#else
#include <stdio.h>
#include <xmmintrin.h>
#include <sys/mman.h>
static void ch(int c) { putchar(c); }
#endif
float dc_vu0_vf[32][4];
uint32_t func_0051DE70(uint32_t a) { return a; }
uint32_t func_0051E0E0(uint32_t a) { return a; }
uint32_t func_00518AB0(uint32_t a, uint32_t b) { return a + b; }
uint32_t func_0051A470(uint32_t a, uint32_t b) { return a + b; }
float func_00516C70(uint32_t a) { return (float)(int)a; }
uint32_t func_005165D0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, float f) { return a + b + c + d + e + (uint32_t)(int)f; }
uint32_t Matrix4_Multiply(uint32_t a, uint32_t b, uint32_t c) { return a + b + c; }
static void hex(uint32_t v) { for (int k = 28; k >= 0; k -= 4) ch("0123456789abcdef"[v >> k & 15]); ch(' '); }
static void str(const char *s) { while (*s) ch(*s++); }
static uint32_t rs = 0x12345678u, h;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t rbits(void) {
    const uint32_t k = rnd() & 63, m = rnd();
    if (k == 0) return 0;
    if (k == 1) return 0x80000000u;
    if (k == 2) return m & 0x807FFFFFu;
    if (k == 3) return 0x7E000000u | (m & 0x80FFFFFFu);
    if (k == 4) return 0x7F800000u | (m & 0x80000000u);
    if (k == 5) return 0x3F800000u;
    return (m & 0x807FFFFFu) | (0x38000000u + ((rnd() & 15) << 23));
}
static void out(const uint32_t *p, int n) { for (int k = 0; k < n; k++) { uint32_t v = p[k]; if ((v & 0x7FFFFFFFu) > 0x7F800000u) v = 0x7FC00000u; h = (h ^ v) * 0x01000193u + (h >> 15); } }
#ifndef CASES
#define CASES 500
#endif
#define U(p) ((uint32_t)(uintptr_t)(p))
static uint32_t seen[2];
static uint32_t s[48] __attribute__((aligned(32))), a[48] __attribute__((aligned(32))), t[16] __attribute__((aligned(32)));
int main(void) {
#ifndef __sh__
    _mm_setcsr(_mm_getcsr() | 0x8040);
    if (mmap((void *)0x870000, 0x40000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 1;
#endif
    for (int step = 0; step < 8; step++) {
        str("block "); hex(step);
        for (int blk = 0; blk < 8; blk++) {
            h = 0x811C9DC5u;
            for (int i = 0; i < CASES; i++) {
                for (int k = 0; k < 48; k++) { s[k] = rbits(); a[k] = rnd(); }
                for (int k = 0; k < 16; k++) t[k] = rbits();
                const float x = *(volatile float *)&t[8], y = *(volatile float *)&t[9], z = *(volatile float *)&t[10];
                const uint32_t d = i & 1 ? U(s) : U(a);
                switch (step) {
                case 0: ds_trans(d, U(s), x, y, z); break;
                case 1: ds_scale(d, U(s), x, y, z); break;
                case 2: for (int k = 12; k < 15; k++) if (!(s[k] & 0x7F800000u)) s[k] &= 0x80000000u;
                        ds_node(d, U(s), U(t)); break;
                case 3: ds_copy(d, U(s) + 16); break;
                case 4: ds_trans(U(s) + 16 * (rnd() & 7), U(s) + 64, x, y, z); break;   /* overlaps */
                case 5: ds_scale(U(s) + 16 * (rnd() & 7), U(s) + 64, x, y, z); break;
                case 6: {   /* the centre of a mesh set against the planes: slopes and distances of a camera, or anything */
                        float *c = &mc_cam.nzn, p[3];
                        uint32_t *w = (uint32_t *)c;
                        for (int k = 0; k < 6; k++) w[k] = t[k];
                        if (i & 6) { w[0] = 0xBC000000u; w[1] = 0xC7000000u | (w[1] & 0x7FFFFF); for (int k = 2; k < 6; k++) w[k] = 0x3F000000u | (w[k] & 0x7FFFFF); s[30] |= 0x80000000u; }
                        mc_centre(U(s), U(s) + 64, p, p + 1, p + 2);
                        a[0] = mc_beyond(p[0], p[1], p[2]); a[1] = mc_beyond(x, y, z); a[2] = mc_beyond(x, y, *(volatile float *)&s[30]);
                        seen[a[2]]++;
                        break; }
                case 7: for (int k = 0; k < 80; k++) ((uint32_t *)0x0089C800)[k] = rnd();
                        *(uint32_t *)0x00873E88 = rnd() & 1; *(uint8_t *)0x00873E87 = rnd() & 1 ? 0x80 : rnd();
                        { const uint32_t st = rnd(), fl = rnd(); mc_reset_b(st, fl); }
                        out((uint32_t *)0x0089C800, 80);
                        break;
                }
                out(a, 48); out(s, 48);
            }
            hex(h);
        }
        ch('\n');
    }
    str("inside, beyond "); hex(seen[0]); hex(seen[1]); ch('\n');
#ifdef __sh__
    done();
#endif
    return 0;
}
#ifdef __sh__
void _start(void) { main(); }
#endif
