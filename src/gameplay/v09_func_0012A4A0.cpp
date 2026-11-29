#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
struct E { u8 a; u8 b; u8 c; s32 d; E() : a(0), b(0), c(0), d(-1) {} };
extern "C" void* func_0013EAE0(void* p, u32 o, u32 n);
struct Vec {
    E* p; u32 n; u32 c;
    void push() {
        if (c <= n) {
            u32 nc = n * 2;
            nc = nc ? nc : 4;
            p = (E*)func_0013EAE0(p, c * sizeof(E), nc * sizeof(E));
            c = nc;
        }
        new (&p[n++]) E();
    }
    void reserve(u32 nc) { p = (E*)func_0013EAE0(p, c * sizeof(E), nc * sizeof(E)); c = nc; }
    void grow() { u32 nc = n * 2; if (nc == 0) nc = 4; reserve(nc); }
    E& at(u32 i) { return p[i]; }
    E& back() { return at(n - 1); }
};
struct R8 { s32 a; s32 b; };
struct T8 { s32 a; u8 b; u8 c; u8 d; u8 e; };
struct P { s32 tok; void* fs; char pad0[8]; char lex[8]; s32 f18; char pad1[0x64 - 0x1C]; Vec blk; };
extern "C" s32 func_0013C050(void*);
extern "C" s32 func_00126B10(P*);
extern "C" E* func_00126490(Vec*);
extern "C" void func_00126AE0(P*);
extern "C" s32 func_001269F0(P*);
extern "C" void func_00126960(P*, const char*);
extern "C" s32 func_00137050(void*);
extern "C" s32 func_00137030(void*);
extern "C" s32 func_00136F20(void*, s32);
extern "C" void func_00126930(void*, s32, s32, s32, s32, s32);
extern "C" R8 func_00126540(P*, s32);
extern "C" R8 func_00125370(P*, s32);
extern "C" s32 func_00136AA0(void*, const R8&);
extern "C" void func_001264B0(P*, s32, s32);
extern "C" s32 func_00125320(P*);
extern "C" void func_00124430(P*);
extern "C" void func_00131CD0(P*, s32, s32);
extern "C" void func_00138220(void*, T8*);
extern "C" const char D_007AB5C0[];
extern "C" const char D_007AB570[];
extern "C" const char D_007AB6A0[];
extern "C" const char D_007AB660[];
extern "C" void func_0012A4A0(P* s) {
    s->tok = func_0013C050(s->lex);
    s->blk.push();
    s->blk.back().a = 1;
    s->blk.back().b = 0;
    s32 r = func_00126B10(s);
    for (;;) {
        switch (s->tok) {
        case 0x2E:
            r = -1;
            func_00126AE0(s);
            if (s->tok == 0x131) {
                func_00126AE0(s);
                if (!func_001269F0(s)) func_00126960(s, D_007AB5C0);
                s32 k = func_00137050(s->fs);
                func_00126930(s->fs, 0x21, func_00136F20(s->fs, -1), k, 0, 0);
            } else {
                s32 k = func_00136F20(s->fs, r);
                func_00126930(s->fs, 1, k, func_00136AA0(s->fs, func_00126540(s, 0x102)), 0, 0);
                if (func_001269F0(s)) func_001264B0(s, 0xE, 0);
            }
            func_00126490(&s->blk)->d = -2;
            func_00126490(&s->blk)->c = 0;
            continue;
        case 0x5B:
            if (s->f18 == 0xA) func_00126960(s, D_007AB570);
            func_00126AE0(s);
            func_00125370(s, 0);
            func_00126540(s, 0x5D);
            r = -1;
            if (func_001269F0(s)) func_001264B0(s, 0xE, 0);
            func_00126490(&s->blk)->d = -2;
            func_00126490(&s->blk)->c = 0;
            continue;
        case 0x130:
        case 0x12F: {
            if (func_00126490(&s->blk)->d == -1) break;
            if (func_00125320(s)) break;
            s32 t = s->tok;
            func_00126AE0(s);
            if (r < 0) {
                func_001264B0(s, 0x26, (t == 0x130) ? -1 : 1);
            } else {
                s32 k = func_00137050(s->fs);
                r = (t == 0x130) ? -1 : 1;
                func_00126930(s->fs, 0x27, func_00136F20(s->fs, -1), k, 0, r);
            }
            break;
        }
        case 0x28:
            if (func_00126490(&s->blk)->d != -1) {
                if (r < 0) {
                    s32 a = func_00137050(s->fs);
                    s32 b = func_00137050(s->fs);
                    s32 c = func_00136F20(s->fs, -1);
                    func_00126930(s->fs, 7, c, a, b, func_00136F20(s->fs, -1));
                } else {
                    func_00126930(s->fs, 0xA, func_00136F20(s->fs, -1), 0, 0, 0);
                }
            } else {
                func_00126930(s->fs, 0xA, func_00136F20(s->fs, -1), 0, 0, 0);
            }
            func_00126490(&s->blk)->d = -1;
            func_00126AE0(s);
            func_00124430(s);
            continue;
        }
        break;
    }
    s32 d = s->blk.at(*(volatile u32*)&s->blk.n - 1).d;
    s->blk.n--;
    if (d == -1) func_00126960(s, D_007AB6A0);
    if (d == -2) {
        s32 x = -1;
        s32 y = x;
        if (s->tok == 0x134) {
            func_00126AE0(s);
            func_00125370(s, 0);
            x = func_00137030(s->fs);
        }
        if (s->tok == 0x140) {
            func_00126AE0(s);
            func_00126930(s->fs, 0x1E, func_00136F20(s->fs, -1), 0, 0, 0);
            func_00131CD0(s, 0x2C, 0x141);
            y = func_00137030(s->fs);
        }
        func_00126540(s, 0x7B);
        if (y != -1) func_00137050(s->fs);
        if (x != -1) func_00137050(s->fs);
        func_00126930(s->fs, 0x3B, func_00136F20(s->fs, -1), x, y, 0);
        func_00131CD0(s, 0x3B, 0x7D);
        s32 e = func_00137050(s->fs);
        s32 f = func_00137050(s->fs);
        s32 g = func_00137050(s->fs);
        s32 h = func_00136F20(s->fs, -1);
        void* fs = s->fs;
        T8 t;
        t.b = 0xB;
        t.c = h;
        t.a = g;
        t.d = f;
        t.e = e;
        func_00138220(fs, &t);
        func_00137050(s->fs);
    } else {
        func_00126960(s, D_007AB660);
    }
}
