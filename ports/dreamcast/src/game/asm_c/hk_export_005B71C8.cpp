/* func_005B71C8 (solver info, elements, schemas, accumulators) -- Havok: after the solver, each row's impulse and what is left of its
 * right side go to the constraint's own memory; contacts near their largest impulse are listed over the schemas already read.
 * Returns how many are listed (also in the first word of the schemas).
 * What the rows need of the two bodies (angular velocities, difference of the linear ones) is read once a pair, not once a row.
 * Same operations in the same order as the original. VU0 registers are not written: they are scratch.
 * Verification: tests/asm_c/test_hkexport.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts", "no-move-loop-invariants")
#include "hk_vu.h"
/* accumulator: summed linear velocity at +0x40, angular at +0x50; pointers here are to +0x40 */
#define BODY(o) FP(acc + (o) + 0x40)
/* by component: a's angular, b's angular, a's linear minus b's */
static __attribute__((noinline)) void both(f32 *w, const f32 *a, const f32 *b) {
    for (int k = 3; k; k--) { const f32 la = ld(a), lb = ld(b); st(w, a[3]); st(w, b[3]); st(w, la - lb); }
}
/* linear row: directions for the difference, a's and b's angular velocity at +0, +0x10, +0x20 */
static __attribute__((noinline)) f32 lin(const f32 *r, const f32 *w) {
    const f32 *a = at(r, 4), *b = at(r, 8);
    f32 x = ld(w) * ld(a); x = x + ld(w) * ld(b); x = x + ld(w) * ld(r);
    f32 y = ld(w) * ld(a); y = y + ld(w) * ld(b); y = y + ld(w) * ld(r);
    f32 z = ld(w) * ld(a); z = z + ld(w) * ld(b); z = z + ld(w) * ld(r);
    return (x + y) + z;
}
/* angular row: +0 and +0x10 */
static __attribute__((noinline)) f32 ang(const f32 *r, const f32 *w) {
    const f32 *b = at(r, 4);
    f32 x = ld(w) * ld(r); x = x + ld(w) * ld(b); skip(w, 1);
    f32 y = ld(w) * ld(r); y = y + ld(w) * ld(b); skip(w, 1);
    f32 z = ld(w) * ld(r); z = z + ld(w) * ld(b);
    return (x + y) + z;
}
/* bytes and elements of the row types 5 to 24 */
static const uint8_t SIZE[] = {48, 64, 64, 64, 80, 64, 32, 48, 48, 64, 48, 48, 48, 48, 112, 112, 112, 144, 32, 32}, ELEMS[] = {1, 1, 1, 2, 3, 1, 1, 1, 2, 3, 1, 1, 1, 1, 2, 2, 3, 4, 0, 0};

extern "C" u32 func_005B71C8(u32 info, u32 el, u32 sch, u32 acc) {   /* argmask: 4 0 0 - */
    const f32 inv = *FP(info + 0x10C), v = inv * (f32)*(s32 *)(uintptr_t)(info + 0x114), k = inv * *FP(info + 0x50), kf = inv * *FP(info + 0x58);
    const f32 *e = FP(el); const f32 *A, *B; f32 w[9], moved[8]; u32 s = sch, out, tag, step, count = 0;
#define PUT(imp, left) do { const f32 l_ = (left); f32 *o_ = FP(out); o_[0] = (imp); o_[1] = l_; out += step; } while (0)
    A = B = 0; out = tag = step = 0;
    for (int t = 1; ; t = *(signed char *)(uintptr_t)s) {   /* the first is a pair header, whatever its type says */
        switch (t) {
        default: case 0: U32(sch) = count; return count;
        case 1:
            A = BODY(U16(s + 4) << 7); B = BODY(U16(s + 6) << 7); out = U32(s + 8); tag = U32(s + 12); step = U8(s + 1); s += 16;
            if (!out) { for (int u; (u = *(signed char *)(uintptr_t)s - 5) >= 0 && u < 20; ) { e += ELEMS[u]; s += SIZE[u]; } }
            both(w, A, B); break;
        case 2: s += U32(s + 4); break;
        case 3: out += step * U8(s + 4); s += 16; break;
        case 0x11: case 0x12:   /* contact with a largest impulse */
            if (*FP(s + 0x2C) * fl(0x3F7D70A4u) < *e) { count++; u32 *l = &U32(sch + 16 * count); l[2] = out; l[0] = 0; l[1] = tag; }   /* before the row is read, as in the original */
            /* fall through */
        case 5: case 6: case 7: case 0xF: case 0x10: {
            const f32 r = lin(FP(s), w); PUT(*e, *FP(s + 12) * k - r * v); e++; s += t == 6 || t == 7 ? 0x40 : 0x30; break;
        }
        case 9: *FP(s + 12) = *FP(s + 12) + e[2];   /* fall through */
        case 8: { const f32 r = lin(FP(s), w); PUT(*e, e[1] * (*FP(s + 12) * k - r * v)); e += t - 6; s += t == 9 ? 0x50 : 0x40; break; }
        case 0xA: {   /* a's and b's linear velocity along two directions */
            const f32 *r = FP(s), *b = at(r, 4), *c = at(r, 8), *d = at(r, 12), *p = A, *q = B, *u = w; f32 c3[3];
            for (int j = 0; j < 3; j++) { f32 x = ld(u) * ld(c); x = x + ld(u) * ld(d); skip(u, 1); const f32 y = ld(p) * ld(r); c3[j] = x + (y - ld(q) * ld(b)); }
            PUT(*e, *FP(s + 12) * k - ((c3[0] + c3[1]) + c3[2]) * v); e++; s += 0x40; break;
        }
        case 0xB: case 0xC: { const f32 r = ang(FP(s), w); PUT(*e, *FP(s + 0x1C) * inv - r * v); e++; s += t == 0xB ? 0x20 : 0x30; break; }
        case 0xE: *FP(s + 0x1C) = *FP(s + 0x1C) + e[2];   /* fall through */
        case 0xD: { const f32 r = ang(FP(s), w); PUT(*e, e[1] * (*FP(s + 0x1C) * inv - r * v)); e += t - 0xB; s += t == 0xE ? 0x40 : 0x30; break; }
        case 0x13: case 0x14: {   /* two contacts */
            const f32 r = lin(FP(s), w), q = lin(FP(s + 0x30), w);
            PUT(e[0], *FP(s + 12) * k - r * v); PUT(e[1], *FP(s + 0x3C) * k - q * v); e += 2; s += 0x70; break;
        }
        case 0x15: case 0x16: {   /* friction, 0x16 with turning: to the contact's own memory */
            const bool turn = t == 0x16; const f32 r = lin(FP(s), w), q = lin(FP(s + 0x30), w), m = e[turn ? 3 : 2];
            f32 *o = FP(U32(s + (turn ? 0x8C : 0x68))); const f32 a = (*FP(s + 12) * kf - r * v) * m, b = (*FP(s + 0x3C) * kf - q * v) * m;
            if (turn) { const f32 x = ang(FP(s + 0x60), w); o[4] = e[2]; o[5] = ((*FP(s + 0x7C) * kf - x * v) * m) * m; }
            o[0] = e[0]; o[1] = a; o[2] = e[1]; o[3] = b; e += turn ? 4 : 3; s += turn ? 0x90 : 0x70; break;
        }
        case 0x17: s += 0x20; break;
        case 0x18: {   /* surface velocity: added to a copy of one body's linear one */
            const f32 *&x = U32(s + 0x10) ? B : A; const f32 *p = FP(s);
            if (x != moved) memcpy(moved, x, 32);
            for (int j = 0; j < 3; j++) moved[j] = moved[j] + p[j];
            x = moved; both(w, A, B); s += 0x20; break;
        }
        case 0x1A: case 0x1B: {   /* chain: row i between bodies i and i + 1 */
            const u32 n = U16(s + 2), m = t == 0x1A ? n : 3 * n;
            if (!out) e += m;
            else {
                u32 r = s + 16; const u32 *id = &U32(t == 0x1A ? r + n * 0x40 + 4 : r + n * 0x130 + 16); f32 c[9];
                for (u32 i = 0; i < m; i++, r += 0x30) { both(c, BODY(id[i]), BODY(id[i + 1])); const f32 x = lin(FP(r), c); PUT(*e, *FP(r + 12) * inv - x * v); e++; }
            }
            s += U32(s + 4); break;
        }
        case 0x1C: {   /* chain of ragdoll joints: 3 linear, 3 angular rows with limits each */
            const u32 n = U16(s + 4), base = s + 0x20; u32 lim = base + n * 0x4F4 + 0x24; uint8_t *f = &U8(U32(s + 8));
            for (u32 i = 0; i < n; i++) f[i] = U8(lim + 64 * i);
            if (!out) e += 6 * n;
            else {
                u32 l = base, a = base + n * 0x90; const u32 *id = &U32(base + n * 0x4F0 + 0x20); f32 c[9];
                for (u32 i = 0; i < n; i++, lim += 64, l += 0x90, e += 6, out += 6 * step) {
                    both(c, BODY(id[i]), BODY(id[i + 1]));
                    /* the original writes all three linear rows to one place: only the third is left */
                    f32 *o = FP(out); const f32 x = lin(FP(l + 0x60), c); o[0] = e[2]; o[1] = *FP(l + 0x6C) * inv - x * v; o += 6;
                    const f32 *g = FP(lim);
                    for (int j = 0; j < 3; j++, a += 0x20, g += 5, o += 2) {
                        f32 y = *FP(a + 0x1C) * inv - ang(FP(a), c) * v; const int b = U8(lim) >> (2 * j) & 3;
                        if (b & 1) {   /* 1: at most, 3: at least the distance to the limit */
                            const f32 z = divf(divf(g[b == 3 ? 2 : 1], *FP(a + 12)) * inv, g[4]) * 1.5f;
                            if (b == 3 ? !(z < y) : !(y < z)) y = z;
                        }
                        o[0] = e[3 + j]; o[1] = y;
                    }
                }
            }
            s += U32(s + 16); break;
        }
        }
    }
}
