/* func_005202F0 () -- the scene's lights to the register shadow: directions of the lights that are on (from two points, or from angles), a
 * list by kind (0 parallel, 3 the last), the vertex program that takes them (table 0x768C30, 32 bytes: id, most of each kind, all, two
 * marks), up to max[0] colours and directions, then func_00536940 sends the last four rows.
 * Lights: 8 x 0x84 bytes at 0x89C190: on, type 4, kind 8, colour 0xC, colour times strength 0x1C, direction 0x30, place 0x3C, aim 0x48,
 * angles 0x60, order 0x6C. Kinds are 0-3: above, the lists would overlap, and the original then reads kind and count again. All off, as after 0x51F240, is the common case.
 * Verification: tests/asm_c/test_lights.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-tree-loop-distribute-patterns")
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define U32(a) (*(u32 *)(uintptr_t)(a))
#define F32(a) (*(f32 *)(uintptr_t)(a))
#define P(p) ((u32)(uintptr_t)(p))
extern "C" { u32 func_00517F30(u32, u32); u32 func_005180C0(u32, u32, u32); u32 func_00520E40(u32, u32, u32, u32); u32 func_00520F30(u32, u32, u32, u32);
             u32 func_00521020(u32, u32, u32, u32); u32 func_00536940(void); }
enum { L = 0x89C190, SIZE = 0x84, BY = L + 0x4A4, CNT = L + 0x4E4, MODE = 0x89C684, REC = 0x89C6A0, TAB = 0x768C30, MOST = 0x768C70, NTAB = 0x87288C, COL = 0x8A41A0, DIR = 0x8A41E0 };
struct prog { u32 id, most[4], all, may, fits; };
struct rec { u32 id, n[4], all, x[2]; };
static __attribute__((noinline)) void aim(u32 l) {
#ifdef __sh__
    f32 v[4], m[16] __attribute__((aligned(16)));
#else
    static f32 v[4], m[16] __attribute__((aligned(16)));   /* host test: below 4 GB */
#endif
    const u32 t = U32(l + 4);
    if (t == 16 || t == 4) for (int k = 0; k < 3; k++) v[k] = F32(l + 0x48 + 4 * k) - F32(l + 0x3C + 4 * k);
    else if (t == 32 || t == 8) {
        const u32 o = U32(l + 0x6C), a = U32(l + 0x60), b = U32(l + 0x64), c = U32(l + 0x68);
        if (o == 4) func_00521020(P(m), a, b, c); else if (o == 1) func_00520F30(P(m), a, b, c); else if (!o) func_00520E40(P(m), a, b, c);
        v[0] = v[1] = 0.0f; v[2] = -1.0f; func_005180C0(P(v), P(m), P(v));
    } else return;
    func_00517F30(l + 0x30, P(v));
}
static __attribute__((noinline)) void dir(u32 i, u32 l) { u32 d = DIR + ((i & 255) << 4); for (int k = 0; k < 3; k++) F32(d + 4 * k) = -F32(l + 0x30 + 4 * k); U32(d + 12) = 0; }
extern "C" void func_005202F0(void) {   /* argmask: 0 0 0 - */
    u32 on[8], n = 0; s32 last = 0;
    for (u32 l = L; l < L + 8 * SIZE; l += SIZE) if (U32(l) == 1) aim(l);
    for (int k = 0; k < 4; k++) U32(CNT + 4 * k) = 0;
    for (u32 l = L; l < L + 8 * SIZE; l += SIZE) {
        if (U32(l) != 1) continue;
        const u32 k = U32(l + 8), c = U32(CNT + 4 * k);
        if ((s32)c >= (s32)U32(MOST + 4 * k)) continue;
        U32(BY + 16 * k + 4 * c) = l; U32(CNT + 4 * k) = c + 1; on[n++] = l; if (k == 3) last = 1;
    }
    prog *const tab = (prog *)(uintptr_t)TAB, *const end = tab + ((s32)U32(NTAB) > 0 ? U32(NTAB) : 0);
    rec *r = (rec *)(uintptr_t)REC;
    for (s32 t = 0; t <= last; t++, r++) {   /* 1: with the lights of the last kind */
        for (prog *p = tab; p < end; p++) p->may = 1;
        r->n[0] = r->n[1] = r->n[2] = r->n[3] = r->all = 0;
        bool found = false;
        for (u32 i = 0; i < n && !found; i++) {
            const u32 k = U32(on[i] + 8); bool took = false;
            for (prog *p = tab; p < end; p++) p->fits = 1;
            for (prog *p = tab; p < end; p++) {
                if (!p->may || (!t && k == 3)) continue;
                if (r->n[k] >= p->most[k]) { p->fits = 0; continue; }
                took = true; if (p->all == r->all + 1) { found = true; r->id = p->id; break; }
            }
            if (!took) continue;
            r->n[k]++; r->all++;
            if (!found) for (prog *p = tab; p < end; p++) if (!p->fits) p->may = 0;
        }
        if (!found) { prog *p = tab; while (p < end && !p->may) p++; r->id = p < end ? p->id : 2; }
    }
    if (!last) { const u32 *s = (const u32 *)(uintptr_t)REC; u32 *d = (u32 *)(uintptr_t)(REC + 32); for (int k = 8; k; k--) *d++ = *s++; }
    const s32 used = (s32)U32(CNT), most = (s32)U32(MOST); s32 i = 0;
    for (; i < used; i++) {
        const u32 l = U32(BY + 4 * i), c = COL + ((i & 255) << 4); for (int k = 0; k < 12; k += 4) U32(c + k) = U32(l + 0x1C + k); U32(c + 12) = 0; dir(i, l);
    }
    for (; i < most; i++) { u32 *c = (u32 *)(uintptr_t)(COL + ((i & 255) << 4)); c[0] = c[1] = c[2] = c[3] = 0; }
    u32 mode = 0;
    if (U32(REC + 0x30) || U32(REC + 0x10)) {
        mode = used < most ? 2 : 1; if (mode == 2) for (s32 j = 0; j < (s32)U32(CNT + 12); j++) dir(j + 2, U32(BY + 48 + 4 * j));
    }
    U32(MODE) = mode; func_00536940();
}
