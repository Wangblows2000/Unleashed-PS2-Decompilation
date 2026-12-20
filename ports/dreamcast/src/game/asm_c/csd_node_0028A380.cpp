/* func_0028A380 (node, attr, parent, scene) -- CSD per-node transform / colour build, decomp
 * src/gameplay/s12j_func_0028A380.cpp with its matrix-stack leaves in the same unit (b190p DR PROF: 0.41 ms/frame
 * self, plus 0028D690 0.16; one cast node = up to 9 calls of 3..115-instruction leaves):
 *   0028DEA0 / 0028D670 (stack top: object *0x873164 {-, n, array}; top = array[n - 1]; D670: *0x873168 = top),
 *   0028F730 (w *= *0x8813C0, h *= *0x8813C4), 0028F7B0 (*0x8813F8), 0028D690 / 0028DA40 / 0028D8F0 / 0028D7C0
 *   (translate, 4 anchor modes), 0028DB90 (rotate; cos 0x67AFC8 then sin 0x67B2A0 stay calls), 0028DD60 (scale).
 * Every statement is the decomp unit's own, in its order, on the same globals (src 0x873168, dst 0x87316C read
 * again after each store, as the separate functions do): same loads, stores and float operations. 0028AA10 and
 * 0028A8B0 (native: dc_gamefast.c wrap) stay calls. The out-of-line leaves stay linked for their other callers.
 * ABI: as the decomp unit. Host check tests/asm_c/test_csd_node.sh (-m32, against the decomp units themselves). */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef uint8_t u8; typedef float f32;
struct F6 { f32 a, b, c, d, e, f; };
struct Mx { f32 a, b, c, d, e, f; F6 *p18; F6 *p1C; };
struct Stk { u32 w0; s32 n; Mx **v; };
struct Nd { char pad[0x20]; u32 c20; u32 c24; u32 c28; f32 w, h; f32 rot; f32 sx, sy; char pad40[4]; u32 c44; char pad48[0x34]; u32 flags; };
struct X { char pad[0x34]; u32 fl; };
struct Y { s32 n; char pad[0x3C]; f32 sc; };
union Col { u32 w; u8 b[4]; };
extern "C" Stk *D_00873164;
extern "C" Mx *D_00873168;
extern "C" Mx *D_0087316C;
extern "C" f32 D_008813C0, D_008813C4, D_008813F8;
extern "C" f32 func_0067AFC8(f32);
extern "C" f32 func_0067B2A0(f32);
extern "C" void func_0028AA10(Nd *, Y *, X *);
extern "C" void func_0028A8B0(Nd *);
#define CN_INL static inline __attribute__((always_inline))

CN_INL Mx *cn_top(void) { Stk *s = D_00873164; s32 n = s->n; Mx **v = s->v; return v[n - 1]; }   /* 0028DEA0 */
CN_INL void cn_copy4(void) {   /* the unequal-pointer tail of 0028D7C0 / 0028DA40 / 0028D8F0 */
    if (D_0087316C != D_00873168) {
        D_0087316C->a = D_00873168->a;
        D_0087316C->b = D_00873168->b;
        D_0087316C->d = D_00873168->d;
        D_0087316C->e = D_00873168->e;
        if (D_0087316C->p1C) {
            D_0087316C->p1C->a = D_00873168->p1C->a;
            D_0087316C->p1C->b = D_00873168->p1C->b;
            D_0087316C->p1C->d = D_00873168->p1C->d;
            D_0087316C->p1C->e = D_00873168->p1C->e;
        }
        if (D_0087316C->p18) {
            D_0087316C->p18->a = D_00873168->p18->a;
            D_0087316C->p18->b = D_00873168->p18->b;
            D_0087316C->p18->d = D_00873168->p18->d;
            D_0087316C->p18->e = D_00873168->p18->e;
        }
    }
}
CN_INL void cn_d690(f32 x, f32 y) {
    D_0087316C->c = D_00873168->c + (D_00873168->a * x + D_00873168->b * y);
    D_0087316C->f = D_00873168->f + (D_00873168->d * x + D_00873168->e * y);
    if (D_0087316C != D_00873168) {
        D_0087316C->a = D_00873168->a;
        D_0087316C->b = D_00873168->b;
        D_0087316C->d = D_00873168->d;
        D_0087316C->e = D_00873168->e;
        if (D_0087316C->p1C) *D_0087316C->p1C = *D_00873168->p1C;
        if (D_0087316C->p18) *D_0087316C->p18 = *D_00873168->p18;
    }
}
CN_INL void cn_da40(f32 a, f32 b) {
    D_0087316C->c = D_00873168->c + D_00873168->a * a;
    D_0087316C->f = b;
    cn_copy4();
}
CN_INL void cn_d8f0(f32 a, f32 b) {
    D_0087316C->c = a;
    D_0087316C->f = D_00873168->f + D_00873168->e * b;
    cn_copy4();
}
CN_INL void cn_d7c0(f32 x, f32 y) {
    D_0087316C->c = x;
    D_0087316C->f = y;
    cn_copy4();
}
CN_INL void cn_db90(f32 deg) {
    f32 r = 0.017453292f * deg;
    f32 cs = func_0067AFC8(r);
    f32 sn = func_0067B2A0(r);
    f32 ns = -1.0f * sn;
    f32 a = D_00873168->a;
    f32 d = D_00873168->d;
    D_0087316C->a = a * cs + D_00873168->b * ns;
    D_0087316C->b = a * sn + D_00873168->b * cs;
    D_0087316C->c = D_00873168->c;
    D_0087316C->d = D_00873168->d * cs + D_00873168->e * ns;
    D_0087316C->e = d * sn + D_00873168->e * cs;
    D_0087316C->f = D_00873168->f;
    if (D_0087316C->p1C) {
        F6 *s2 = D_00873168->p1C;
        f32 a2 = s2->a;
        f32 d2 = s2->d;
        D_0087316C->p1C->a = a2 * cs + D_00873168->p1C->b * ns + 0.0f;
        D_0087316C->p1C->b = a2 * sn + D_00873168->p1C->b * cs + 0.0f;
        D_0087316C->p1C->d = D_00873168->p1C->d * cs + D_00873168->p1C->e * ns + 0.0f;
        D_0087316C->p1C->e = d2 * sn + D_00873168->p1C->e * cs + 0.0f;
    }
    if (D_0087316C != D_00873168 && D_0087316C->p18) {
        F6 *s = D_00873168->p18;
        F6 *t = D_0087316C->p18;
        t->a = s->a;
        t->b = s->b;
        t->c = s->c;
        t->d = s->d;
        t->e = s->e;
        t->f = s->f;
    }
}
CN_INL void cn_dd60(f32 sx, f32 sy) {
    D_0087316C->a = D_00873168->a * sx;
    D_0087316C->b = D_00873168->b * sy;
    D_0087316C->d = D_00873168->d * sx;
    D_0087316C->e = D_00873168->e * sy;
    if (D_0087316C->p18) {
        D_0087316C->p18->a = D_00873168->p18->a * sx;
        D_0087316C->p18->b = D_00873168->p18->b * sy;
        D_0087316C->p18->d = D_00873168->p18->d * sx;
        D_0087316C->p18->e = D_00873168->p18->e * sy;
    }
    if (D_0087316C != D_00873168) {
        D_0087316C->c = D_00873168->c;
        D_0087316C->f = D_00873168->f;
        if (D_0087316C->p1C) *D_0087316C->p1C = *D_00873168->p1C;
    }
}

extern "C" void func_0028A380(Nd *s, X *x, Nd *par, Y *y) {
    u32 fl = x->fl;
    if (s->flags & 0x10000) {
        Mx *m = cn_top();
        f32 w = s->w;
        f32 h = s->h;
        w = w * D_008813C0;   /* 0028F730: lwc1 global, lwc1 *a0, mul.s (value, global), per word */
        h = h * D_008813C4;
        f32 sc = 1.3333f;
        if (y->n > 0) sc = y->sc;
        h = h * (D_008813F8 / sc);
        switch (fl & 0x300) {
        case 0x300: cn_d690(w, h); break;
        case 0x100: cn_da40(w, h); break;
        case 0x200: cn_d8f0(w, h); break;
        case 0: cn_d7c0(w, h); break;
        }
        int keep = fl & 2;
        if (!keep) {
            m->a = m->p18->a;
            m->b = m->p18->b;
            m->d = m->p18->d;
            m->e = m->p18->e;
            m->p1C->a = 1.0f;
            m->p1C->b = 0.0f;
            m->p1C->d = 0.0f;
            m->p1C->e = 1.0f;
        }
        f32 sx = 1.0f;
        f32 sy = sx;
        int ex = 0;
        switch (fl & 0xC00) {
        case 0x400:
            if (!keep) {
                m->b = 0.0f;
                m->d = 0.0f;
                m->e = 1.0f;
                m->p18->b = 0.0f;
                m->p18->d = 0.0f;
                m->p18->e = 1.0f;
            } else {
                m->a = m->p1C->a;
                m->b = m->p1C->b;
                m->d = m->p1C->d;
                m->e = m->p1C->e;
                m->p18->e = 1.0f;
                sx = m->p18->a;
                ex = 1;
            }
            break;
        case 0x800:
            if (!keep) {
                m->a = 1.0f;
                m->b = 0.0f;
                m->d = 0.0f;
                m->p18->a = 1.0f;
                m->p18->b = 0.0f;
                m->p18->d = 0.0f;
            } else {
                m->a = m->p1C->a;
                m->b = m->p1C->b;
                m->d = m->p1C->d;
                m->e = m->p1C->e;
                m->p18->a = 1.0f;
                sy = m->p18->e;
                ex = 1;
            }
            break;
        case 0:
            if (!keep) {
                m->a = 1.0f;
                m->b = 0.0f;
                m->d = 0.0f;
                m->e = 1.0f;
                m->p18->a = 1.0f;
                m->p18->b = 0.0f;
                m->p18->d = 0.0f;
                m->p18->e = 1.0f;
            } else {
                m->a = m->p1C->a;
                m->b = m->p1C->b;
                m->d = m->p1C->d;
                m->e = m->p1C->e;
                m->p18->a = 1.0f;
                m->p18->b = 0.0f;
                m->p18->d = 0.0f;
                m->p18->e = 1.0f;
            }
            break;
        }
        D_00873168 = cn_top();   /* 0028D670 */
        cn_db90(s->rot);
        cn_dd60(s->sx, s->sy);
        if (ex) cn_dd60(sx, sy);
        func_0028AA10(s, y, x);
    }
    if (s->flags & 0x20000) {
        s->c20 = s->c28;
        if (par && (fl & 0x10)) s->c20 = s->c28 | par->c20;
    }
    if (s->flags & 0x40000) {
        s->c24 = s->c44;
        if (par && (fl & 8)) {
            Col me, pc, r;
            me.w = s->c44;
            pc.w = par->c24;
            for (int i = 0; i < 4; i++) r.b[i] = me.b[i] * pc.b[i] / 255;
            s->c24 = r.w;
        }
        func_0028A8B0(s);
    }
}
