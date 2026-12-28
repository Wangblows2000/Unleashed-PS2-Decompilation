/* Poses left for later (dc_gamefast.c, func_0039C150 / dc_pose_read) against the original, which samples in every update: random motions
 * (looped, once, backwards), blends, motion changes, any run of updates without a reader.  Two worlds of the same bytes, one a side; at every
 * read the poses must be equal (a quaternion or its negative), after every update the motion object's own fields, and no pose nobody read may be older than four updates.
 * tests/asm_c/test_poselazy.sh */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define A8 u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
extern "C" {
u32 o_func_0039C150(A8);   /* the original on world 0 */
u32 __wrap_func_0039C150(A8);
u32 func_0039AC60(A8);
void dc_pose_read(u32);
extern long gf_samples;
unsigned dc_mips_argsp;
static unsigned char *h_sp;
unsigned char *h_frame(unsigned n) { static unsigned k; k = (k + 1) & 31; (void)n; return h_sp + k * 0x1000; }
u32 func_0051CF00(u32 p, u32 obj, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { for (u32 k = 0; k < M32(obj + 0x28) * 0x30; k += 4) M32(p + k) = 0x3F000000 + k; return 1; }
u32 func_00290430(A8) { return 0; }
u32 func_0039CD70(u32 s, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return M32(s + 0x108); }
u32 func_0039CC60(u32 s, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return M32(s + 0x124) >> 3 & 1; }
u32 func_000DB420(A8) { return 0; }
}
static u32 rs = 1;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
enum { W0 = 0x00F00000, W1 = 0x00F80000, SZ = 0x80000, N = 6 };
/* a world: 0x0 object {+0x28 n}, 0x100 motion object, 0x400 / 0x600 two samplers, 0x1000 data, channels, streams; the poses at 0x40000 */
static u32 stream(u32 p, int kind_of, u32 end) {   /* 0 rotation, 1 translation, 2 scale; returns the end */
    u32 tm = 0;
    for (;;) {
        const u32 h = rnd(), t = tm > end ? end : tm;
        u32 kind = (h & 3) << 14, sz;
        if (!kind_of && kind == 0x4000u) kind |= (1u + (h >> 2) % 3) << 12;
        if (!kind_of) sz = (kind & 0xC000u) == 0x8000u ? 2 : (kind & 0xC000u) == 0x4000u ? 6 : 10;
        else sz = kind == 0x8000u ? 2 : kind == 0 ? 4 : 8;
        M16(p) = (uint16_t)(kind | t | (t == end ? kind_of ? 0x2000u : 0x800u : 0u));
        for (u32 j = 2; j < sz; j += 2) M16(p + j) = (uint16_t)(kind_of ? 0x3C00 + rnd() % 0x400 : (rnd() & 0x8000) | (0x3400 + rnd() % 0x800));   /* a rotation's numbers are 0.25 to 1: with zeros two keys can be a half turn apart (dot 0), and either way round is right */
        p += sz;
        if (t == end) return p;
        tm += 1 + (h >> 8) % 12;
    }
}
static void sampler(u32 b, u32 mo, u32 dat, u32 end, u32 &sp) {
    M32(mo + 4) = dat; M32(mo) = b;
    M32(dat) = 0x10000u | (rnd() & 1 ? 2 : 1); M16(dat + 4) = 0; M16(dat + 6) = (uint16_t)end; M32(dat + 0xC) = N;
    for (u32 c = 0; c < 7; c++) {
        const u32 tab = dat + 0x80 + 0x40 * c, ch = dat + 0x400 + 0x200 * c;
        M32(dat + 0x2C + 4 * c) = tab; M32(mo + 0xC + 4 * c) = ch;
        for (u32 i = 0; i < N; i++) {
            if (rnd() % 6 == 0) { M32(tab + 4 * i) = 0; M32(ch + (c ? 0x28 : 0x40) * i) = 0xFFFFFFFFu; continue; }
            M32(tab + 4 * i) = sp; sp = (stream(sp, c == 0 ? 0 : c < 4 ? 1 : 2, end) + 3) & ~3u;
        }
    }
    func_0039AC60(mo, dat, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
static void world(u32 b, u32 seed) {
    rs = seed; memset((void *)(uintptr_t)b, 0, SZ);
    const u32 s = b + 0x100; u32 sp = b + 0x8000;
    M32(b + 0x28) = N;
    sampler(b, b + 0x400, b + 0x1000, 20 + rnd() % 80, sp); sampler(b, b + 0x600, b + 0x3000, 20 + rnd() % 80, sp);
    if (sp > b + 0x3F000) abort();
    M32(s) = 0x856240; M32(s + 4) = b; *(volatile uint8_t *)(uintptr_t)(s + 0x20) = rnd() & 1; M32(s + 0x24) = rnd() % 4 ? 0xFFFFFFFFu : 1u; M32(s + 0x138) = rnd() % 3 ? 0 : rnd() & 7;
    for (u32 k = 0; k < 3; k++) M32(s + 0xF0 + 4 * k) = b + 0x40000 + 0x1000 * k;
    M32(s + 0x108) = b + 0x700; M16(b + 0x704) = 0; M16(b + 0x706) = M16(b + 0x1006);
    M32(s + 0x118) = b + 0x400; M32(s + 0x124) = rnd() % 4 ? 1 : rnd() & 3; MF(s + 0x130) = 0.3f;
}
int main(int c, char **v) {
    if (mmap((void *)0x00700000, 0x00A00000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return perror("mmap"), 2;
    h_sp = (unsigned char *)0x00E00000;
    long bad = 0, signs = 0, reads = 0, upd = 0; const u32 runs = c > 1 ? atoi(v[1]) : 4000;
    for (u32 seed = 1; seed <= runs && bad < 6; seed++) {
        dc_pose_read(W1 + 0x40000);   /* the next world lies at the same addresses: nothing left open from the last */
        world(W0, seed * 7919); world(W1, seed * 7919);
        u32 quiet = 0;   /* a stretch nobody reads in */
        const f32 dt0 = (f32)(1 + rnd() % 8) * 0.5f;
        for (u32 step = 0; step < 120; step++) {
            const u32 s0 = W0 + 0x100, s1 = W1 + 0x100, ev = rnd() % 60;
            const f32 dt = rnd() % 3 ? dt0 : dt0 + 0.25f * (f32)(rnd() & 7);
            if (ev == 0) for (u32 b = W0; b <= W1; b += W1 - W0) {   /* a blend into the other motion; the pose of now is read first, as the game's callers do (0x39C9E0) */
                const u32 s = b + 0x100, m = M32(s + 0x118) == b + 0x400;
                if (b == W1) dc_pose_read(M32(s + 0xF0));
                for (u32 k = 0; k < N * 0x30; k += 4) M32(b + 0x41000 + k) = M32(b + 0x40000 + k);
                M32(s + 0x118) = m ? b + 0x600 : b + 0x400; M16(b + 0x706) = M16(m ? b + 0x3006 : b + 0x1006);
                MF(s + 0x110) = 0; MF(s + 0x134) = 0; M32(s + 0x12C) = 1; M32(s + 0x124) = 1;
            }
            o_func_0039C150(s0, 0, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0);
            __wrap_func_0039C150(s1, 0, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0);
            upd++;
            if (rnd() % 20 == 0) MF(s0 + 0x110) = MF(s1 + 0x110) = (f32)(rnd() % 20);   /* the frame set between update and picture (0x39C070) */
            for (u32 k = 0x24; k < 0x13C; k += 4) if ((k < 0x40 || k >= 0x100) && k != 0x108 && k != 0x118 && M32(s0 + k) != M32(s1 + k) && bad++ < 6) printf("seed %u step %u: field %x: %08x %08x\n", seed, step, k, M32(s0 + k), M32(s1 + k));
            if (quiet) quiet--;
            else if (rnd() % 12 == 0) quiet = rnd() % 14;
            if (!quiet) for (u32 r = 0; r <= rnd() % 2; r++) {
                dc_pose_read(M32(s1 + 0xF0)); reads++;
                for (u32 n = 0; n < N; n++) {
                    const u32 p = W0 + 0x40000 + n * 0x30, q = W1 + 0x40000 + n * 0x30;
                    /* the sign of a quaternion hangs on which keys were passed one by one (0x39B510): all four or none, the products of a matrix are the same and the
                     * blend 0x517580 takes the shorter way whatever the signs */
                    int d = 0, eq = 1, ng = 1;
                    for (u32 k = 0; k < 0x30; k += 4) if (k < 0x10 || k >= 0x20) d |= M32(p + k) != M32(q + k);
                    for (u32 k = 0x10; k < 0x20; k += 4) eq &= MF(p + k) == MF(q + k), ng &= MF(p + k) == -MF(q + k);
                    d |= !eq && !ng; signs += !eq;
                    if (d && bad++ < 6) { printf("seed %u step %u: node %u:", seed, step, n); for (u32 k = 0; k < 0x30; k += 4) printf(" %08x/%08x", M32(p + k), M32(q + k)); puts(""); }
                }
            }
        }
    }
    printf("poselazy: %ld updates, %ld reads, %ld samples made, %ld quaternions with the other sign, bad %ld\n", upd, reads, gf_samples, signs, bad);
    return bad != 0;
}
