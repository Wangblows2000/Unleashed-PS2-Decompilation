/* harness of test_mopp.sh: the walks through Havok's bounding trees (MOPP) with a box (0x630FE0) and a ray (0x62F5E0), translated originals
 * against src/game/asm_c/mopp_*.cpp. PS2 addresses 0x00700000-0x01100000 are mapped at their own place. */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
extern "C" { volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u64 dc_rmemo[2048]; }   /* resolve memo: empty, every call goes to mips_resolve */
static u32 tr[1 << 16], ntr, ncall, trA[1 << 16], ntrA; static u64 seedv; static int h_trap;
static void T(u32 w) { if (ntr < (1u << 16)) tr[ntr++] = w; else h_trap++; }
static u32 hsh(u32 a, u32 b) { u64 x = seedv ^ ((u64)a << 32 | b); x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 33; return (u32)x; }
static u8 h_stack[1 << 20] __attribute__((aligned(16))); static u32 h_sp;
extern "C" u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
/* ---- func_00630FE0 MOPP AABB query walk (translated, recursion included) vs native: random well-formed MOPP trees
 * (axis / diagonal splits with 8- and 16-bit offsets, double / single / 24-bit cuts, 8-24-bit jumps, chunk jumps,
 * rescales, primitive offsets, properties, 0x0D skips, terminals of every width, returns), random scaled and unscaled
 * query boxes around the tree's planes, a hit array that fills up (0x5484A0 grows it) and the once-flag at 0x8A4D40
 * clear (0x5B6E50). Compared: memory, call trace, v0 ---- */
extern "C" {
u32 orig_00630FE0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_00630FE0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#ifndef M8
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#endif
#define MQT_LO 0x00FA0000u
extern "C" u32 func_00554BF0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }   /* error path: never */
extern "C" u32 func_00555C20(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }
extern "C" u32 func_00555B10(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }
#define MQT_SZ 0x00020000u
static u8 mqS[MQT_SZ], mqA[MQT_SZ];
extern "C" u32 func_005484A0(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x5484); T(a0); T(a1); T(a2);
    M32(a0 + 8) = (M32(a0 + 8) & 0xC0000000u) | ((M32(a0 + 8) & 0x3FFFFFFFu) + 1 + (hsh(++ncall, a2) & 7));
    return hsh(ncall, 0x5484);
}
extern "C" u32 func_005B6E50(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x5B6E); T(a0);   /* its second argument and, with nothing found, the walk's result are left-over registers in the original */
    const u32 h = hsh(++ncall, 0x5B6E);
    return (h & 3) ? (h | 1) & 0xFF01u : 0x100u;   /* low byte 0 sometimes: the flag stays clear */
}
static u32 mq_seed, mq_n, mq_pool[4];   /* 24-bit cut values shared with the unscaled query (equal-value compares) */
static u32 mq_r(u32 k) { return hsh(mq_seed, 0x40000 + (mq_n++ ^ (k << 20))); }
static u32 mq_gen(u32 p, u32 end, int depth);
static u32 mq_leaf(u32 p) {
    const u32 h = mq_r(1);
    switch (h % 6) {
    case 0: M8(p) = 0x00; return p + 1;
    case 1: case 2: M8(p) = (u8)(0x30 + (h >> 4) % 32); return p + 1;
    default: {
        const u32 w = (h >> 8) % 4;
        M8(p) = (u8)(0x50 + w);
        for (u32 j = 0; j <= w; j++) M8(p + 1 + j) = (u8)mq_r(2 + j);
        return p + 2 + w;
    }
    }
}
static u32 mq_two(u32 p, u32 hdr, u32 end, int depth, u32 offpos, int wide) {   /* left child at p + hdr, right after it */
    const u32 l = mq_gen(p + hdr, end, depth + 1);
    const u32 off = l - (p + hdr);
    if (!wide && off > 255) return 0;
    if (wide) { M8(p + offpos) = (u8)(off >> 8); M8(p + offpos + 1) = (u8)off; }
    else M8(p + offpos) = (u8)off;
    return mq_gen(l, end, depth + 1);
}
static u32 mq_gen(u32 p, u32 end, int depth) {
    if (depth > 7 || p + 64 > end) return mq_leaf(p);
    const u32 h = mq_r(3);
    const u32 kind = h % 20;
    const u32 b1 = mq_r(4) & 0xFF, b2 = mq_r(5) & 0xFF;
    switch (kind) {
    case 0: case 1: return mq_leaf(p);
    case 2: case 3: {   /* axis split */
        M8(p) = (u8)(0x10 + (h >> 8) % 3); M8(p + 1) = (u8)(b1 < b2 ? b1 : b2); M8(p + 2) = (u8)(b1 < b2 ? b2 : b1);
        const u32 r = mq_two(p, 4, end, depth, 3, 0); return r ? r : mq_leaf(p);
    }
    case 4: case 5: {   /* diagonal split */
        M8(p) = (u8)(0x13 + (h >> 8) % 10); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2;
        const u32 r = mq_two(p, 4, end, depth, 3, 0); return r ? r : mq_leaf(p);
    }
    case 6: {   /* double cut */
        M8(p) = (u8)(0x20 + (h >> 8) % 3); M8(p + 1) = (u8)b1;
        const u32 r = mq_two(p, 3, end, depth, 2, 0); return r ? r : mq_leaf(p);
    }
    case 7: {   /* 16-bit split: o1 padding before the left child */
        const u32 pad = (h >> 12) % 3;
        M8(p) = (u8)(0x23 + (h >> 8) % 3); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2;   /* unordered: every branch pair */
        M8(p + 3) = 0; M8(p + 4) = (u8)pad;
        for (u32 j = 0; j < pad; j++) M8(p + 7 + j) = (u8)mq_r(6);
        const u32 l = mq_gen(p + 7 + pad, end, depth + 1);
        const u32 off = l - (p + 7);
        M8(p + 5) = (u8)(off >> 8); M8(p + 6) = (u8)off;
        return mq_gen(l, end, depth + 1);
    }
    case 8: M8(p) = (u8)(0x26 + (h >> 8) % 3); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2; return mq_gen(p + 3, end, depth + 1);
    case 9: {
        M8(p) = (u8)(0x29 + (h >> 8) % 3);
        const u32 a = mq_pool[(h >> 12) & 3], b = mq_pool[(h >> 14) & 3];
        M8(p + 1) = (u8)(a >> 16); M8(p + 2) = (u8)(a >> 8); M8(p + 3) = (u8)a; M8(p + 4) = (u8)(b >> 16); M8(p + 5) = (u8)(b >> 8); M8(p + 6) = (u8)b;
        return mq_gen(p + 7, end, depth + 1);
    }
    case 10: {   /* jumps over padding */
        const u32 w = (h >> 8) % 3, pad = (h >> 12) % 5;
        M8(p) = (u8)(0x05 + w);
        for (u32 j = 0; j <= w; j++) M8(p + 1 + j) = 0;
        M8(p + 1 + w) = (u8)pad;
        for (u32 j = 0; j < pad; j++) M8(p + 2 + w + j) = (u8)mq_r(8);
        return mq_gen(p + 2 + w + pad, end, depth + 1);
    }
    case 11: M8(p) = (u8)(0x01 + (h >> 8) % 4); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2; M8(p + 3) = (u8)mq_r(9); return mq_gen(p + 4, end, depth + 1);
    case 12: { const u32 w = (h >> 8) % 3; M8(p) = (u8)(0x09 + w); const u32 n = w == 2 ? 4 : w + 1;
        for (u32 j = 1; j <= n; j++) M8(p + j) = (u8)mq_r(10 + j); return mq_gen(p + 1 + n, end, depth + 1); }
    case 13: { const u32 w = (h >> 8) % 3, op = (h >> 12) % 4; M8(p) = (u8)(0x60 + 4 * w + op); const u32 n = w == 2 ? 4 : w + 1;
        for (u32 j = 1; j <= n; j++) M8(p + j) = (u8)mq_r(20 + j); return mq_gen(p + 1 + n, end, depth + 1); }
    case 14: M8(p) = 0x0D; for (u32 j = 1; j < 5; j++) M8(p + j) = (u8)mq_r(30 + j); return mq_gen(p + 5, end, depth + 1);
    case 15: if (depth < 3) { M8(p) = 0x0C; M8(p + 1) = 0; M8(p + 2) = (u8)((h >> 8) % 4); return p + 3; } return mq_leaf(p);
    default: {   /* more splits */
        M8(p) = (u8)(0x10 + (h >> 8) % 13); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2;
        const u32 r = mq_two(p, 4, end, depth, 3, 0); return r ? r : mq_leaf(p);
    }
    }
}
static const u32 mq_jt[0x6C] = {   /* the ELF's table at 0x827770 */
    0x631b78, 0x631590, 0x631590, 0x631590, 0x631590, 0x631508, 0x631518, 0x631538, 0x631b08, 0x6316a0, 0x631758, 0x631820,
    0x631560, 0x631588, 0x631b08, 0x631b08, 0x631340, 0x631340, 0x631340, 0x631078, 0x6310a8, 0x6310e0, 0x631110, 0x631148,
    0x631178, 0x6311b0, 0x6311f8, 0x631248, 0x631298, 0x631b08, 0x631b08, 0x631b08, 0x6313a8, 0x6313a8, 0x6313a8, 0x6313f0,
    0x6313f0, 0x6313f0, 0x631478, 0x631478, 0x631478, 0x6314a8, 0x6314a8, 0x6314a8, 0x631b08, 0x631b08, 0x631b08, 0x631b08,
    0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968,
    0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968,
    0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x6318f8, 0x631900, 0x631918, 0x631938,
    0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08,
    0x6319d0, 0x6319d0, 0x6319d0, 0x6319d0, 0x631aa0, 0x631aa0, 0x631aa0, 0x631aa0, 0x631ac8, 0x631ac8, 0x631ac8, 0x631ac8 };
static int test_mopp(u32 N) {
    long bad = 0, n_ = 0, hits = 0, grows = 0;
    for (u32 k = 0; k < 0x6C; k++) M32(0x00827770u + 4 * k) = mq_jt[k];
    for (u32 seed = 1; seed <= N; seed++) {
        seedv = seed * 0xA24BAED4963EE407ull; mq_seed = seed; mq_n = 0;
        memset((void *)(uintptr_t)MQT_LO, 0, MQT_SZ);
        const u32 code = MQT_LO, chunks = MQT_LO + 0x8000, th = MQT_LO + 0x9000, q = MQT_LO + 0x9100, cobj = MQT_LO + 0x9200;
        const u32 arr = MQT_LO + 0x9300, data = MQT_LO + 0xA000;
        for (u32 k = 0; k < 4; k++) mq_pool[k] = hsh(seed, 90 + k) & 0xFFFFFF;
        mq_gen(code, code + 0x7000, 0);
        for (u32 c = 0; c < 4; c++) mq_gen(chunks + 512 * c, chunks + 512 * c + 400, 5);
        const u32 g = hsh(seed, 1);
        const int sc = (g % 4) ? 0 : (int)(g >> 2 & 1) + 1;   /* query scale: mostly the byte range (plane-boundary hits), else 2-3 times */
        for (u32 a = 0; a < 3; a++) {
            int32_t lo = (int32_t)(hsh(seed, 10 + a) % (280u * (u32)(sc + 1))) - 20, w = (int32_t)(hsh(seed, 20 + a) % (sc ? 200u : 90u));
            if ((hsh(seed, 30 + a) & 7) == 0) w = -(w % 5);
            M32(q + 4 * a) = (u32)lo; M32(q + 0x10 + 4 * a) = (u32)(lo + w);
            M32(q + 0x20 + 4 * a) = hsh(seed, 40 + a) % 64;
            int32_t ulo = (int32_t)(hsh(seed, 50 + a) & 0xFFFFFF) - 0x100000, uw = (int32_t)(hsh(seed, 60 + a) % 0x400000);
            M32(th + 0x10 + 4 * a) = (u32)ulo; M32(th + 0x20 + 4 * a) = (u32)(ulo + uw);
            const u32 e = hsh(seed, 100 + a);   /* unscaled box ends on the tree's 24-bit cut values (+-1) */
            if (e & 1) M32(th + 0x10 + 4 * a) = mq_pool[e >> 1 & 3] + (e >> 3) % 3 - 1;
            if (e & 0x100) M32(th + 0x20 + 4 * a) = mq_pool[e >> 9 & 3] + (e >> 11) % 3 - 1;
        }
        M32(q + 0xC) = hsh(seed, 70); M32(q + 0x1C) = hsh(seed, 71);
        M32(q + 0x2C) = hsh(seed, 72) % 5000; M32(q + 0x30) = hsh(seed, 73) % 12; M32(q + 0x34) = hsh(seed, 74);
        M32(th) = arr; M32(th + 0x30) = cobj; M32(th + 0x34) = (hsh(seed, 75) & 1) ? 0xFFFFFF00u : hsh(seed, 76);
        M32(cobj + 0x20) = chunks;
        M32(arr) = data; M32(arr + 4) = hsh(seed, 77) % 8; M32(arr + 8) = (M32(arr + 4) + hsh(seed, 78) % 4) | ((hsh(seed, 79) & 1) << 31);   /* hkArray flag bit; 1 << 30 is ours: test_fixed */
        M8(0x008A4D40u) = (hsh(seed, 80) % 50) ? 1 : 0;
        const u32 s1 = hsh(seed, 81) & 0xFFFF;
        memcpy(mqS, (void *)(uintptr_t)MQT_LO, MQT_SZ);
        const u8 flag0 = M8(0x008A4D40u);
        u32 rv[2]; u8 fl[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)MQT_LO, mqS, MQT_SZ);
            M8(0x008A4D40u) = flag0;
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? func_00630FE0 : orig_00630FE0)(th, q, code, s1, 0x5555u, 0x6666u, 0x7777u, 0x8888u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            fl[v] = M8(0x008A4D40u);
            if (!v) { memcpy(mqA, (void *)(uintptr_t)MQT_LO, MQT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; hits += M32(arr + 4); grows += ncall;
        if (((flag0 && rv[0] != rv[1]) || fl[0] != fl[1] || memcmp(mqA, (void *)(uintptr_t)MQT_LO, MQT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < MQT_SZ && mqA[o] == ((u8 *)(uintptr_t)MQT_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("630FE0 MISMATCH seed %u: v0 %08x/%08x flag %u/%u trace %u/%u (first diff %u), mem diff at %08x, hits %u/%u\n", seed, rv[0], rv[1],
                   fl[0], fl[1], ntrA, ntr, k, MQT_LO + o, ((u32 *)(void *)mqA)[(arr + 4 - MQT_LO) / 4], M32(arr + 4));
        }
    }
    printf("func_00630FE0: %ld queries (%ld hits, %ld stub calls), %ld mismatches\n", n_, hits, grows, bad);
    return bad != 0;
}

/* ---- func_0062F5E0 MOPP long-ray walk (translated, recursion included) vs native: the MOPP trees of test_mopp, rays
 * crossing / along / outside the planes in both directions (axis-parallel and degenerate ones too), rescales, slab cuts
 * (8- and 24-bit), chunk jumps; leaves through a container (child shape into the frame buffer), an optional filter
 * (hkBool), then the shape's cast with the hit output (key stack, early-out fraction that shortens the ray) or the
 * collector call. Compared: memory, call trace, v0 ---- */
extern "C" {
u32 orig_0062F5E0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_0062F5E0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#define RT_LO 0x00FC0000u
#define RT_SZ 0x00020000u
static u8 rtS[RT_SZ], rtA[RT_SZ];
static void rt_put(u32 a, f32 f) { memcpy((void *)(uintptr_t)a, &f, 4); }
static f32 rt_get(u32 a) { f32 f; memcpy(&f, (void *)(uintptr_t)a, 4); return f; }
static u32 s_gcs(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* container +0x1C */
    T(0x6C5); T(a0); T(a1); T(a3);
    M32(a2) = a1;   /* the frame buffer (not compared) */
    return RT_LO + 0x9600 + 0x40 * (hsh(++ncall, a1) & 1);
}
static u32 s_flt(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* filter +0x8 */
    T(0xF17); T(a1); T(a2); T(a3); T(t0); T(t1);
    const u32 h = hsh(++ncall, t1);
    M8(a0) = (u8)((h & 7) ? 1 : 0);
    return h;
}
static u32 s_sray(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* shape +0x28 */
    T(0x5A1); T(a1); T(a2); T(a3); T(M32(a3 + 0x40));
    const u32 h = hsh(++ncall, a1 ^ M32(a3 + 0x40));
    const int hit = (h & 3) != 0;
    M8(a0) = (u8)hit;
    if (hit) rt_put(a3 + 0x10, rt_get(a3 + 0x10) * (f32)(h >> 8 & 0xFF) / 256.0f);
    return h;
}
static u32 s_scol(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* shape +0x18 */
    T(0x5C0); T(a0); T(a1); T(M32(a2)); T(M32(a2 + 4)); T(M32(a2 + 8)); T(M32(a2 + 12)); T(a3);
    const u32 h = hsh(++ncall, M32(a2 + 4));
    if (h & 1) rt_put(a3 + 4, rt_get(a3 + 4) * (f32)(h >> 8 & 0xFF) / 256.0f);
    return h;
}
static int test_ray(u32 N) {
    long bad = 0, n_ = 0, calls = 0;
    for (u32 k = 0; k < 0x6C; k++) M32(0x008275C0u + 4 * k) = 0;
    {   /* the ELF's table at 0x8275C0 */
        static const u32 jt[0x6C] = {
            0x630b20, 0x630440, 0x630440, 0x630440, 0x630440, 0x6303b0, 0x6303c0, 0x6303e0, 0x630ab0, 0x630800, 0x630880, 0x630910,
            0x630408, 0x630438, 0x630ab0, 0x630ab0, 0x62fab0, 0x62fab0, 0x62fab0, 0x62f6a0, 0x62f6e0, 0x62f728, 0x62f768, 0x62f7b0,
            0x62f7f0, 0x62f838, 0x62f890, 0x62f8f0, 0x62f950, 0x630ab0, 0x630ab0, 0x630ab0, 0x62f9b0, 0x62f9b0, 0x62f9b0, 0x62fa10,
            0x62fa10, 0x62fa10, 0x630188, 0x630188, 0x630188, 0x630100, 0x630100, 0x630100, 0x630ab0, 0x630ab0, 0x630ab0, 0x630ab0 };
        for (u32 k = 0; k < 48; k++) M32(0x008275C0u + 4 * k) = jt[k];
        for (u32 k = 0x30; k < 0x50; k++) M32(0x008275C0u + 4 * k) = 0x6306c8;
        M32(0x008275C0u + 4 * 0x50) = 0x630658; M32(0x008275C0u + 4 * 0x51) = 0x630660;
        M32(0x008275C0u + 4 * 0x52) = 0x630678; M32(0x008275C0u + 4 * 0x53) = 0x630698;
        for (u32 k = 0x54; k < 0x60; k++) M32(0x008275C0u + 4 * k) = 0x630ab0;
        for (u32 k = 0x60; k < 0x64; k++) M32(0x008275C0u + 4 * k) = 0x6309b0;
        for (u32 k = 0x64; k < 0x68; k++) M32(0x008275C0u + 4 * k) = 0x630a48;
        for (u32 k = 0x68; k < 0x6C; k++) M32(0x008275C0u + 4 * k) = 0x630a70;
    }
    for (u32 seed = 1; seed <= N / 3; seed++) {
        seedv = seed * 0x9FB21C651E98DF25ull; mq_seed = seed ^ 0x5A5A5A; mq_n = 0;
        memset((void *)(uintptr_t)RT_LO, 0, RT_SZ);
        const u32 code = RT_LO, chunks = RT_LO + 0x8000, th = RT_LO + 0x9000, ci = RT_LO + 0x9100, q = RT_LO + 0x9200, ray = RT_LO + 0x9300;
        const u32 ctr = RT_LO + 0x9400, flt = RT_LO + 0x9420, out = RT_LO + 0x9700, col = RT_LO + 0x9800, col2 = RT_LO + 0x9880;
        for (u32 k = 0; k < 4; k++) mq_pool[k] = hsh(seed, 90 + k) % 300;
        mq_gen(code, code + 0x7000, 0);
        for (u32 c = 0; c < 4; c++) mq_gen(chunks + 512 * c, chunks + 512 * c + 400, 5);
        const u32 g = hsh(seed, 1);
        /* the ray: from / to in the byte range, sometimes axis-parallel, reversed or degenerate */
        for (u32 a = 0; a < 4; a++) {
            const f32 fr = (g >> 14 & 1) ? (f32)(hsh(seed, 120 + a) & 0xFFFFF) / 1048576.0f : 0.0f;   /* rounded sums too */
            const f32 f = (f32)(int32_t)(hsh(seed, 10 + a) % 300) - 20.0f + (f32)(hsh(seed, 20 + a) & 3) * 0.25f + fr;
            f32 t = (f32)(int32_t)(hsh(seed, 30 + a) % 300) - 20.0f + (f32)(hsh(seed, 40 + a) & 3) * 0.25f - fr * 0.375f;
            if ((hsh(seed, 50 + a) & 7) == 0) t = f;
            rt_put(ray + 4 * a, f); rt_put(ray + 16 + 4 * a, t);
        }
        if ((g & 31) == 0) for (u32 a = 0; a < 4; a++) rt_put(ray + 16 + 4 * a, rt_get(ray + 4 * a));
        for (u32 a = 0; a < 4; a++) {
            rt_put(q + 4 * a, (f32)(int32_t)(hsh(seed, 60 + a) % 9) - 4.0f);
            const f32 fw = (g >> 15 & 1) ? (f32)(hsh(seed, 130 + a) & 0xFFFFF) / 1048576.0f : 0.0f;
            rt_put(th + 0x20 + 4 * a, (f32)(int32_t)(hsh(seed, 70 + a) % 400) - 50.0f + fw);
            rt_put(th + 0x30 + 4 * a, (f32)(int32_t)(hsh(seed, 80 + a) % 400) - 50.0f - fw * 0.625f);
            rt_put(ci + 0x10 + 4 * a, (f32)(int32_t)(hsh(seed, 100 + a) % 7) - 3.0f);
        }
        M32(q + 0x10) = hsh(seed, 110) % 4; rt_put(q + 0x14, (g >> 5 & 1) ? 1.0f : 0.5f); M32(q + 0x18) = hsh(seed, 111) % 3000; M32(q + 0x1C) = hsh(seed, 112);
        M32(th + 0x10) = ci; M32(ci + 0x20) = chunks; rt_put(th + 0x14, (g >> 6 & 1) ? 1.0f : 0.75f);
        M32(th + 0x44) = (g >> 7 & 3) == 0 ? 0 : flt;
        rt_put(th + 0x54, (g >> 9 & 3) == 0 ? 0.5f : 1.0f);
        M32(th + 0x58) = (g >> 11 & 1) ? out : 0;
        M32(th + 0x5C) = col2; M32(th + 0x60) = col; M32(th + 0x64) = ctr; M32(th + 0x68) = (g >> 12 & 1) ? 0xFFFFFF00u : hsh(seed, 113);
        rt_put(out + 0x10, 1.0f); M32(out + 0x40) = hsh(seed, 114) % 3;
        M32(col + 8) = hsh(seed, 115); rt_put(col2 + 4, 1.0f);
        M32(ctr) = RT_LO + 0x9500; M32(RT_LO + 0x9500 + 0x1C) = 0x00100090u;
        M32(flt) = RT_LO + 0x9540; M32(RT_LO + 0x9540 + 0x08) = 0x00100094u;
        for (u32 s = 0; s < 2; s++) { M32(RT_LO + 0x9600 + 0x40 * s) = RT_LO + 0x9580; }
        M32(RT_LO + 0x9580 + 0x28) = 0x00100098u; M32(RT_LO + 0x9580 + 0x18) = 0x0010009Cu;
        M8(0x008A4D38u) = (hsh(seed, 116) % 50) ? 1 : 0;
        const u32 chunk = hsh(seed, 117) & 0xFFFF;
        const u32 rp = ray;
        memcpy(rtS, (void *)(uintptr_t)RT_LO, RT_SZ);
        const u8 flag0 = M8(0x008A4D38u);
        u32 rv[2]; u8 fl[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)RT_LO, rtS, RT_SZ);
            M8(0x008A4D38u) = flag0;
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? func_0062F5E0 : orig_0062F5E0)(th, q, code, rp, chunk, 0x6666u, 0x7777u, 0x8888u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            fl[v] = M8(0x008A4D38u); memset((void *)(uintptr_t)ray, 0, 32);   /* the original leaves it clipped, the native as it was */
            if (!v) { memcpy(rtA, (void *)(uintptr_t)RT_LO, RT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        if (((flag0 && rv[0] != rv[1]) || fl[0] != fl[1] || memcmp(rtA, (void *)(uintptr_t)RT_LO, RT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < RT_SZ && rtA[o] == ((u8 *)(uintptr_t)RT_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("62F5E0 MISMATCH seed %u: v0 %08x/%08x flag %u/%u trace %u/%u (first diff %u: %08x/%08x), mem diff at %08x (%08x/%08x)\n", seed, rv[0], rv[1],
                   fl[0], fl[1], ntrA, ntr, k, k < ntrA ? trA[k] : 0, k < ntr ? tr[k] : 0, RT_LO + o,
                   o < RT_SZ ? ((u32 *)(void *)rtA)[o / 4] : 0, o < RT_SZ ? M32(RT_LO + (o & ~3u)) : 0);
        }
    }
    printf("func_0062F5E0: %ld rays (%ld stub calls), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}
extern "C" void *mips_resolve(u32 a) { switch (a) { case 0x00100090: return (void *)s_gcs; case 0x00100094: return (void *)s_flt; case 0x00100098: return (void *)s_sray; case 0x0010009C: return (void *)s_scol; } printf("call of %x\n", a); exit(3); }
extern "C" void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
/* a tree deeper than the native's list of waiting sides, and an array that does not grow */
static int test_fixed(void) {
    const u32 code = MQT_LO, th = MQT_LO + 0x9000, q = MQT_LO + 0x9100, arr = MQT_LO + 0x9300, data = MQT_LO + 0xA000; int bad = 0;
    for (u32 room = 0; room < 100; room += 11) for (int fixed = 0; fixed < 2; fixed++) {
        memset((void *)(uintptr_t)MQT_LO, 0, MQT_SZ); u32 p = code;
        for (int i = 0; i < 40; i++) { M8(p) = 0x10; M8(p + 1) = 200; M8(p + 2) = 10; M8(p + 3) = 1; M8(p + 4) = (u8)(0x30 + i % 32); p += 5; if (i == 20) { M8(p) = 0x09; M8(p + 1) = 100; p += 2; } }
        for (int i = 0; i < 40; i++) {   /* 40 left sides in one another; the right one of each is a leaf far behind */
            const u32 off = code + 0x800 + 2 * i - (p + 7); M8(p) = 0x23; M8(p + 1) = 200; M8(p + 2) = 10; M8(p + 5) = (u8)(off >> 8); M8(p + 6) = (u8)off; p += 7; M8(code + 0x800 + 2 * i) = (u8)(0x30 + i % 32);
            if (i % 9 == 4) { M8(p) = 0x09; M8(p + 1) = (u8)(i + 100); p += 2; }
        }
        M8(p) = 0x35;
        for (u32 a = 0; a < 3; a++) { M32(q + 4 * a) = 100; M32(q + 16 + 4 * a) = 50; }
        M32(th) = arr; M32(arr) = data; M32(arr + 8) = room | (fixed ? 0x40000000u : 0); M8(0x008A4D40u) = 1; memcpy(mqS, (void *)(uintptr_t)MQT_LO, MQT_SZ);
        if (fixed) M32(arr + 8) = 5000; h_sp = 0; ntr = ncall = 0; orig_00630FE0(th, q, code, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); const u32 n = M32(arr + 4); memcpy(mqA, (void *)(uintptr_t)data, 4 * n);
        memcpy((void *)(uintptr_t)MQT_LO, mqS, MQT_SZ); ntr = ncall = 0; func_00630FE0(th, q, code, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const u32 want = fixed && room < n ? room : n; const bool ok = M32(arr + 4) == want && !memcmp(mqA, (void *)(uintptr_t)data, 4 * want) && M32(arr + 12) == (fixed && room < n) && (!fixed || !ncall) && n == 81;
        if (!ok) { bad++; printf("deep tree, room %u, fixed %d: %u of %u hits, full %u, grown %u\n", room, fixed, M32(arr + 4), n, M32(arr + 12), ncall); }
    }
    printf("deep trees and fixed arrays: %d wrong of 20\n", bad); return bad != 0;
}
int main(int argc, char **argv) {
    const u32 N = argc > 1 ? atoi(argv[1]) : 200000;
    if (mmap((void *)0x700000, 0xA00000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    const int bad = test_mopp(N) | test_ray(N) | test_fixed() | (h_trap != 0); printf("test_mopp: %s\n", bad ? "FAIL" : "PASS"); return bad;
}
