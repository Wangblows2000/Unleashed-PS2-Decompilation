/* func_00106E70 (emitter set p, effect data): frees the set's old records, counts the data's emitters (0x106DA0), allocates and presets one
 * 0xBE0-byte record each, fills them from the data's blocks (0x106950, recursive) and sums up what their textures ask for.
 * The original builds each preset part on its stack with seven helpers (0x1081F0, 107E40, 107DC0, 107D40, 107CD0, 107C60, 107BB0) and copies it
 * word by word; every preset is a constant, the words left over on that stack included, so here the record is cleared and the other
 * values stored (preset[]). The 60 bytes in 0x160-0xBDF that the original leaves as the heap had them are cleared too. Inside as well:
 * 0x106950 and its field copies 0x106000, 0x105F70, 0x105ED0, 0x106090, 0x106390, which nobody else calls. 0x106580 (curve) stays a call.
 * p: +0 next record number, +4 0, +8 length, +0xC records, +0x10 record array, +0x18 a word each, +0x1C flags. The result is not used.
 * A block is {kind, ?, size, ?, payload}; kind 9 ends a list. Test: tests/asm_c/test_emitnew.sh. */
#include "ic.h"
typedef uint32_t u32;
typedef uint16_t u16;
typedef int32_t s32;
typedef float f32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define I(a) ((u32)(s32)F(a))   /* cvt.w.s */
#define TEX W(0x00872D80u)      /* gp - 0x51F0: texture list {?, count, array} */
#define MDL W(0x00872D84u)      /* gp - 0x51EC */
#define RATE F(0x00870A28u)     /* gp - 0x7548: 30 frames a second */
#define REC 0xBE0u
extern "C" {
u32 func_000D6BE0(u32 n), func_000D6C10(u32 p), func_00106DA0(u32 d, u32 max);
u32 func_000FF120(u32 l, u32 name, u32 a, u32 b), func_000FF320(u32 l, u32 name), func_00100AD0(u32 l, u32 name), func_00106580(u32 p, u32 r, u32 c, u32 n);
u32 func_00680488(void);
void *memset(void *, int, __SIZE_TYPE__);
}
static inline __attribute__((always_inline)) void words(u32 d, u32 s, u32 n) { do { W(d) = W(s); d += 4; s += 4; } while (--n); }

#define ONE 0x3F800000u
static const struct { u16 at, n; u32 v; } preset[] = {   /* offset, words, value; all others 0 */
    { 0x168, 4, 1 }, { 0x198, 4, ONE }, { 0x1B0, 2, ONE }, { 0x1C0, 2, ONE }, { 0x1D0, 2, ONE }, { 0x1E0, 2, ONE }, { 0x1F0, 2, ONE }, { 0x200, 2, ONE },
    { 0x220, 2, ONE }, { 0x230, 2, ONE }, { 0x25C, 2, ONE }, { 0x264, 1, 0x42700000u }, { 0x268, 1, ONE }, { 0x274, 1, 60 }, { 0x278, 1, 3 },
    { 0x290, 8, ONE }, { 0x2C0, 8, ONE }, { 0x32C, 2, 1 }, { 0x338, 1, 1 }, { 0x374, 1, 3 }, { 0x388, 40, ONE }, { 0x608, 4, 1 }, { 0x630, 40, ONE },
    { 0x8B0, 4, 1 }, { 0x8C4, 1, 2 }, { 0x8D4, 30, ONE }, { 0xA3C, 3, 1 }, { 0xBB4, 1, 0x3DE38E39u }, { 0xBB8, 1, 0x3E638E39u }, { 0xBBC, 1, 0x3EAAAAABu },
    { 0xBC0, 1, 0x3EE38E39u }, { 0xBC4, 1, 0x3F0E38E4u }, { 0xBC8, 1, 0x3F2AAAABu }, { 0xBCC, 1, 0x3F471C72u }, { 0xBD0, 1, 0x3F638E39u }, { 0xBD4, 1, ONE },
    { 0xBD8, 1, 1 },
};
static __attribute__((noinline)) void record(u32 r, u32 id) {
    W(r) = id; W(r + 4) = W(r + 8) = 0xFFFFFFFFu; W(r + 0x14) = 10000; W(r + 0x18) = 0;
    memset((void *)(uintptr_t)(r + 0x160), 0, REC - 0x160);
    for (u32 i = 0; i < sizeof preset / sizeof *preset; i++) {
        u32 d = r + preset[i].at, n = preset[i].n; const u32 v = preset[i].v;
        do { W(d) = v; d += 4; } while (--n);
    }
    for (u32 d = r + 0xA6C; d <= r + 0xACC; d += 16) W(d) = ONE;
}

/* 0x106390: the emitter's own values, d = its block's payload */
static __attribute__((noinline)) void emitter(u32 r, u32 d) {
    W(r + 0x160) = 1;
    words(r + 0x164, d, 5);
    W(r + 0x178) = I(d + 0x14); W(r + 0x17C) = W(d + 0x18); W(r + 0x180) = W(d + 0x1C); W(r + 0x184) = W(d + 0x20);
    for (u32 i = 0; i < 16; i += 4) W(r + 0x188 + i) = I(d + 0x24 + i);
    words(r + 0x198, d + 0x34, 4);
    words(r + 0x1B0, d + 0x44, 24);
    W(r + 0x210) = I(d + 0xA4); W(r + 0x214) = I(d + 0xA8);
    words(r + 0x220, d + 0xAC, 12);
}
/* 0x106090: the values of its particles */
static __attribute__((noinline)) void particles(u32 r, u32 d) {
    W(r + 0x250) = 1;
    W(r + 0x254) = W(d + 0x20C); W(r + 0x258) = W(d + 0x214); W(r + 0x25C) = W(d + 0x210); W(r + 0x260) = W(d + 0x218);
    const u32 u = W(d + 0x21C);
    if ((s32)u < 0) { const f32 h = (f32)(s32)(u >> 1 | (u & 1)); F(r + 0x264) = h + h; } else F(r + 0x264) = (f32)(s32)u;
    W(r + 0x268) = W(d + 0x220); W(r + 0x26C) = W(d + 0x224); W(r + 0x270) = I(d + 0x228);
    words(r + 0x274, d + 0x22C, 3);
    const u32 f = W(d);
    W(r + 0x280) = f >> 21 & 3;
    W(r + 0x284) = (f >> 26 & 0x10) | (f >> 26 & 1) | (f >> 24 & 2) | (f >> 22 & 4) | (f >> 20 & 8);
    words(r + 0x290, d + 0x238, 8);
    W(r + 0x2B0) = W(d + 0x258);
    words(r + 0x2C0, d + 0x25C, 8);
    for (u32 i = 0; i < 48; i += 4) W(r + 0x2E0 + i) = I(d + 0x27C + i);
    words(r + 0x310, d + 0x2AC, 11);
}
static __attribute__((noinline)) u32 frames(u32 lo, u32 hi) {   /* a random time between two, in frames */
    const s32 n = (s32)(func_00680488() & 0x7FFF);
    const f32 a = F(lo), t = (F(hi) - a) * (0x1p-15f * (f32)n);
    return (u32)(s32)((a + t) * RATE);
}

/* 0x106950 (set, list, the next record's address, the block the list belongs to): the list's end */
static __attribute__((noinline)) u32 blocks(u32 p, u32 s, u32 *rec, u32 up) {
    for (u32 k; (k = W(s)) != 9; s += W(s + 8) + 0x10) {
        const u32 r = *rec, d = s + 0x10;
        switch (k) {
        case 0: s = blocks(p, d + W(s + 8), rec, s); continue;
        case 1: {
            u32 l = TEX, v = 0xFFFFFFFFu;
            if (l) v = W(d) >> 31 ? func_000FF320(l, d + 4) : func_000FF120(l, d + 4, W(d) >> 1 & 1, *(const uint8_t *)(uintptr_t)(s + 0x118) != 0);
            W(r + 4) = v;
            l = MDL; v = 0xFFFFFFFFu;
            if (l) v = func_00100AD0(l, s + 0x118);
            W(r + 8) = v;
            emitter(r, up + 0x10);
            particles(r, d);
            W(r + 0xC) = frames(r + 0x254, r + 0x258);
            W(r + 0x10) = frames(r + 0x25C, r + 0x260);
            s = blocks(p, d + W(s + 8), rec, s);
            *rec += REC;
            continue; }
        case 7: {   /* speed curve */
            struct { u32 a[45]; } c;
            const u32 b = (u32)(uintptr_t)&c;
            c.a[0] = 1;
            words(b + 4, d, 3);
            words(b + 0x10, s + 0x20, 10);
            words(b + 0x38, s + 0x50, 10);
            words(b + 0x60, s + 0x80, 10);
            words(b + 0x88, s + 0xB0, 10);
            c.a[44] = W(s + 0x1C);
            func_00106580(p, r, b, W(r + 0x10) - W(r + 0xC));
            continue; }
        case 2:
            W(r + 0x350) = 1; W(r + 0x354) = W(d); W(r + 0x358) = W(d + 4); W(r + 0x35C) = I(d + 8); W(r + 0x360) = W(d + 0xC);
            W(r + 0x364) = I(d + 0x10); W(r + 0x368) = W(d + 0x14); W(r + 0x36C) = I(d + 0x18);
            break;
        case 3: W(r + 0x8C0) = 1; words(r + 0x8C8, d, 3); words(r + 0x8D4, d + 0x10, 30); words(r + 0x94C, d + 0xB0, 30);
            words(r + 0x9C4, d + 0x150, 30); words(r + 0xA3C, d + 0x1F0, 3); break;
        case 4: W(r + 0x618) = 1; words(r + 0x620, d, 168); break;   /* 0x105F70 */
        case 5: W(r + 0x370) = 1; words(r + 0x378, d, 168); break;   /* 0x106000 */
        case 6: W(r + 0xA50) = 1; words(r + 0xA60, d, 96); break;    /* 0x105ED0 */
        default: continue;
        }
        s += W(s + 8) + 0x10;   /* 2-6 are lists of their own: past their end block, too */
    }
    return s;
}

static dc_ic_t ic[2];
extern "C" u32 func_00106E70(u32 p, u32 data) {   /* argmask: 2 0 0 - */
    struct { u32 max, rec; } w;
    u32 a = W(p + 0x10), b;
    if (a) func_000D6C10(a);
    b = W(p + 0x18);
    if (b) func_000D6C10(b);
    W(p + 0x10) = W(p + 0x18) = W(p + 0xC) = 0;
    w.max = 0;
    const s32 n = (s32)func_00106DA0(data + 0x10, (u32)(uintptr_t)&w.max);
    W(p + 0xC) = (u32)n;
    if (n <= 0) return 0;
    W(p + 4) = 0;
    W(p + 8) = w.max;
    a = W(p + 0x10) = func_000D6BE0((u32)n * REC);
    b = W(p + 0x18) = func_000D6BE0((u32)n * 4);
    if (!a || !b) {
        if (a) { func_000D6C10(a); W(p + 0x10) = 0; }
        if (b) { func_000D6C10(b); W(p + 0x18) = 0; }
        return 0;
    }
    for (s32 i = 0; i < n; i++) { W(b + 4 * (u32)i) = 0; record(a + REC * (u32)i, W(p)++); }
    w.rec = a;
    blocks(p, data + 0x10, &w.rec, 0);
    for (s32 i = 0; i < (s32)W(p + 0xC); i++) {
        const u32 r = W(p + 0x10) + REC * (u32)i, t = W(r + 4);
        if (t == 0xFFFFFFFFu) continue;
        const u32 l = TEX, x = t < W(l + 4) ? W(W(l + 8) + 4 * t) : 0;
        if (!x) continue;
        if (((u32 (*)(u32))mips_ic(&ic[0], W(W(x + 0x24) + 0x30)))(x)) W(p + 0x1C) |= 0x20;
        else if (((u32 (*)(u32))mips_ic(&ic[1], W(W(x + 0x24) + 0x2C)))(x) && W(r + 0x278) - 3 < 2) W(p + 0x1C) |= 0x10;
    }
    return 0;
}
