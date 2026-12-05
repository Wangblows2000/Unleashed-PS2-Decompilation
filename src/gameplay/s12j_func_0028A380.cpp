#include "common.h"
struct M2 { f32 e0, e1, e2, e3, e4; };
struct Mt { f32 e0, e1, e2, e3, e4; char pad[4]; M2* a; M2* b; };
struct Nd { char pad[0x20]; u32 c20; u32 c24; u32 c28; f32 w, h; f32 rot; f32 sx, sy; char pad40[4]; u32 c44; char pad48[0x34]; u32 flags; };
struct X { char pad[0x34]; u32 fl; };
struct Y { s32 n; char pad[0x3C]; f32 sc; };
union Col { u32 w; u8 b[4]; };
extern "C" Mt* func_0028DEA0(void);
extern "C" void func_0028F730(f32*, f32*);
extern "C" f32 func_0028F7B0(void);
extern "C" void func_0028D690(f32, f32);
extern "C" void func_0028DA40(f32, f32);
extern "C" void func_0028D8F0(f32, f32);
extern "C" void func_0028D7C0(f32, f32);
extern "C" void func_0028D670(void);
extern "C" void func_0028DB90(f32);
extern "C" void func_0028DD60(f32, f32);
extern "C" void func_0028AA10(Nd*, Y*, X*);
extern "C" void func_0028A8B0(Nd*);
extern "C" void func_0028A380(Nd* s, X* x, Nd* par, Y* y) {
    u32 fl = x->fl;
    if (s->flags & 0x10000) {
        Mt* m = func_0028DEA0();
        f32 w = s->w;
        f32 h = s->h;
        func_0028F730(&w, &h);
        f32 sc = 1.3333f;
        if (y->n > 0) sc = y->sc;
        h = h * (func_0028F7B0() / sc);
        switch (fl & 0x300) {
        case 0x300: func_0028D690(w, h); break;
        case 0x100: func_0028DA40(w, h); break;
        case 0x200: func_0028D8F0(w, h); break;
        case 0: func_0028D7C0(w, h); break;
        }
        int keep = fl & 2;
        if (!keep) {
            m->e0 = m->a->e0;
            m->e1 = m->a->e1;
            m->e3 = m->a->e3;
            m->e4 = m->a->e4;
            m->b->e0 = 1.0f;
            m->b->e1 = 0.0f;
            m->b->e3 = 0.0f;
            m->b->e4 = 1.0f;
        }
        f32 sx = 1.0f;
        f32 sy = sx;
        int ex = 0;
        switch (fl & 0xC00) {
        case 0x400:
            if (!keep) {
                m->e1 = 0.0f;
                m->e3 = 0.0f;
                m->e4 = 1.0f;
                m->a->e1 = 0.0f;
                m->a->e3 = 0.0f;
                m->a->e4 = 1.0f;
            } else {
                m->e0 = m->b->e0;
                m->e1 = m->b->e1;
                m->e3 = m->b->e3;
                m->e4 = m->b->e4;
                m->a->e4 = 1.0f;
                sx = m->a->e0;
                ex = 1;
            }
            break;
        case 0x800:
            if (!keep) {
                m->e0 = 1.0f;
                m->e1 = 0.0f;
                m->e3 = 0.0f;
                m->a->e0 = 1.0f;
                m->a->e1 = 0.0f;
                m->a->e3 = 0.0f;
            } else {
                m->e0 = m->b->e0;
                m->e1 = m->b->e1;
                m->e3 = m->b->e3;
                m->e4 = m->b->e4;
                m->a->e0 = 1.0f;
                sy = m->a->e4;
                ex = 1;
            }
            break;
        case 0:
            if (!keep) {
                m->e0 = 1.0f;
                m->e1 = 0.0f;
                m->e3 = 0.0f;
                m->e4 = 1.0f;
                m->a->e0 = 1.0f;
                m->a->e1 = 0.0f;
                m->a->e3 = 0.0f;
                m->a->e4 = 1.0f;
            } else {
                m->e0 = m->b->e0;
                m->e1 = m->b->e1;
                m->e3 = m->b->e3;
                m->e4 = m->b->e4;
                m->a->e0 = 1.0f;
                m->a->e1 = 0.0f;
                m->a->e3 = 0.0f;
                m->a->e4 = 1.0f;
            }
            break;
        }
        func_0028D670();
        func_0028DB90(s->rot);
        func_0028DD60(s->sx, s->sy);
        if (ex) func_0028DD60(sx, sy);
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
