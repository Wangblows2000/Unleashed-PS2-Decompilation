/* func_00630FE0 (query, scaled box, code, chunk) -- Havok, hkpMoppAabbVirtualMachine: walks the byte code of a bounding tree (MOPP) and
 * adds the primitives whose cells touch the box to the query's array. Query: +0 array, +0x10 top and +0x20 bottom of the box in tree units,
 * +0x30 code object (chunks at +0x20), +0x34 mask of the chunk in a hit. Scaled box: +0 top (+ 1), +0x10 bottom, +0x20 offset, +0x2C
 * number of the first primitive, +0x30 shift.
 * The original calls itself where the box touches both sides of a cut; here the other side waits in a list, and only a tree deeper than
 * the list makes a call. Same hits in the same order.
 * An array with FIXED in its capacity word (rb_mopp in dc_gamefast.c) does not grow: its word +0xC tells that it was full.
 * Property codes (0x60-0x6B) are read over: nothing in this walk uses them. An unknown code ends the walk (the original reports it forever).
 * Verification: tests/asm_c/test_mopp.sh (translated original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef uint8_t u8;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define ONCE (*(volatile signed char *)(uintptr_t)0x008A4D40u)
#define FIXED 0x40000000u
extern "C" u32 func_005B6E50(u32, u32); extern "C" u32 func_005484A0(u32, u32, u32);
extern "C" {   /* a plain name for the walk: the code-order list (src/gametext/text_order.txt) */
struct box { s32 top[3], bot[3]; u32 off[3], prim, shift; };
struct later { const box *q; const u8 *p; u32 chunk; };
enum { DEEP = 16 };
u32 mopp_box_walk(u32 th, const box *q, const u8 *p, u32 chunk) {
    box own[DEEP + 1]; later st[DEEP]; int d = 0; u32 v0 = 0;   /* own[d]: this side's changed copy of the box */
    for (;;) {
        const u32 op = p[0]; const u8 *l, *r; s32 top, bot, c1, c2; u32 id, m, less;
        switch (op) {
        case 0x01: case 0x02: case 0x03: case 0x04: {   /* finer scale */
            box *o = &own[d]; const s32 *u = (const s32 *)(uintptr_t)(th + 0x10); const u32 s = q->shift + op, n = (16u - s) & 31u;
            for (int k = 0; k < 3; k++) { const u32 f = (p[1 + k] + q->off[k]) << op; o->off[k] = f; o->top[k] = (s32)(1u - f + (u32)(u[k] >> n)); o->bot[k] = (s32)((u32)(u[4 + k] >> n) - f); }
            o->prim = q->prim; o->shift = s; q = o; p += 4; continue;
        }
        case 0x05: p += 2 + p[1]; continue;
        case 0x06: p += 3 + (p[1] << 8 | p[2]); continue;
        case 0x07: p += 4 + (p[1] << 16 | p[2] << 8 | p[3]); continue;
        case 0x09: id = q->prim + p[1]; p += 2; goto prim;
        case 0x0A: id = q->prim + (p[1] << 8 | p[2]); p += 3; goto prim;
        case 0x0B: id = (u32)p[1] << 24 | p[2] << 16 | p[3] << 8 | p[4]; p += 5;
        prim: if (q != &own[d]) { const u32 *a = (const u32 *)q; u32 *b = (u32 *)&own[d]; for (int k = 11; k; k--) *b++ = *a++; q = &own[d]; } own[d].prim = id; continue;
        case 0x0C: chunk = p[1] << 8 | p[2]; p = (const u8 *)(uintptr_t)(W(W(th + 0x30) + 0x20) + (chunk << 9)); continue;
        case 0x0D: p += 5; continue;
        case 0x10: case 0x11: case 0x12: top = q->top[op - 0x10]; bot = q->bot[op - 0x10]; c1 = p[1]; c2 = p[2]; goto near4;
        case 0x13: top = q->top[1] + q->top[2]; bot = q->bot[1] + q->bot[2]; m = 2; less = 0; goto diag;
        case 0x14: top = q->top[1] - q->bot[2]; bot = q->bot[1] - q->top[2]; m = 2; less = 255; goto diag;
        case 0x15: top = q->top[0] + q->top[2]; bot = q->bot[0] + q->bot[2]; m = 2; less = 0; goto diag;
        case 0x16: top = q->top[0] - q->bot[2]; bot = q->bot[0] - q->top[2]; m = 2; less = 255; goto diag;
        case 0x17: top = q->top[0] + q->top[1]; bot = q->bot[0] + q->bot[1]; m = 2; less = 0; goto diag;
        case 0x18: top = q->top[0] - q->bot[1]; bot = q->bot[0] - q->top[1]; m = 2; less = 255; goto diag;
        case 0x19: top = q->top[0] + q->top[1] + q->top[2]; bot = q->bot[0] + q->bot[1] + q->bot[2]; m = 3; less = 0; goto diag;
        case 0x1A: top = q->top[0] + q->top[1] - q->bot[2]; bot = q->bot[0] + q->bot[1] - q->top[2]; m = 3; less = 255; goto diag;
        case 0x1B: top = q->top[0] - q->bot[1] + q->top[2]; bot = q->bot[0] - q->top[1] + q->bot[2]; m = 3; less = 255; goto diag;
        case 0x1C: top = q->top[0] - q->bot[1] - q->bot[2]; bot = q->bot[0] - q->top[1] - q->top[2]; m = 3; less = 510;
        diag: c1 = (s32)(p[1] * m - less); c2 = (s32)(p[2] * m - less);
        near4: l = p + 4; r = l + p[3];
        sides:
            if (c2 < top) { if (bot < c1) goto two; p = r; continue; }
            if (bot < c1) { p = l; continue; }
            goto end;
        case 0x20: case 0x21: case 0x22:   /* one plane */
            c1 = p[1]; l = p + 3; r = l + p[2];
            if (!(c1 < q->top[op - 0x20])) { p = l; continue; }
            if (c1 < q->bot[op - 0x20]) { p = r; continue; }
            goto two;
        case 0x23: case 0x24: case 0x25:
            top = q->top[op - 0x23]; bot = q->bot[op - 0x23]; c1 = p[1]; c2 = p[2];
            l = p + 7 + (p[3] << 8 | p[4]); r = p + 7 + (p[5] << 8 | p[6]); goto sides;
        case 0x26: case 0x27: case 0x28:   /* only what lies between two planes */
            if (q->top[op - 0x26] < p[1] || !(q->bot[op - 0x26] < p[2])) goto end;
            p += 3; continue;
        case 0x29: case 0x2A: case 0x2B: {   /* the same in tree units */
            const s32 *u = (const s32 *)(uintptr_t)(th + 0x10) + (op - 0x29);
            if (u[0] < (p[1] << 16 | p[2] << 8 | p[3]) || (p[4] << 16 | p[5] << 8 | p[6]) < u[4]) goto end;
            p += 7; continue;
        }
        case 0x50: id = p[1]; goto hit;
        case 0x51: id = p[1] << 8 | p[2]; goto hit;
        case 0x52: id = p[1] << 16 | p[2] << 8 | p[3]; goto hit;
        case 0x53: id = (u32)p[1] << 24 | p[2] << 16 | p[3] << 8 | p[4]; goto hit;
        case 0x60: case 0x61: case 0x62: case 0x63: p += 2; continue;
        case 0x64: case 0x65: case 0x66: case 0x67: p += 3; continue;
        case 0x68: case 0x69: case 0x6A: case 0x6B: p += 5; continue;
        default: if (op < 0x30 || op > 0x4F) goto end;
            id = op - 0x30;
        hit: {
            const u32 arr = W(th); id += q->prim;
            if (W(arr + 4) == (W(arr + 8) & 0x3FFFFFFFu)) {
                if (W(arr + 8) & FIXED) { W(arr + 12) = 1; goto end; }
                v0 = func_005484A0(arr, 4, id);
            }
            const u32 n = W(arr + 4); W(arr + 4) = n + 1; W(W(arr) + 4 * n) = id | ((chunk << 8) & W(th + 0x34));
        }
            /* fall through */
        case 0x00: end:
            if (!d) return v0;
            d--; q = st[d].q; p = st[d].p; chunk = st[d].chunk; continue;
        }
    two:   /* the left side now, the right one after it */
        if (d == DEEP) { v0 = mopp_box_walk(th, q, l, chunk); p = r; continue; }
        st[d].q = q; st[d].p = r; st[d].chunk = chunk; d++; p = l; v0 = 0;
    }
}
}
extern "C" u32 func_00630FE0(u32 th, u32 b, u32 code, u32 chunk) {   /* argmask: 4 0 0 - */
    if (__builtin_expect(!ONCE, 0)) { const u32 v = func_005B6E50(4, b); ONCE = (signed char)v; if (!ONCE) return v; }
    box q; for (int k = 0; k < 3; k++) { q.top[k] = (s32)W(b + 4 * k); q.bot[k] = (s32)W(b + 16 + 4 * k); q.off[k] = W(b + 32 + 4 * k); }
    q.prim = W(b + 0x2C); q.shift = W(b + 0x30);
    return mopp_box_walk(th, &q, (const u8 *)(uintptr_t)code, chunk);
}
