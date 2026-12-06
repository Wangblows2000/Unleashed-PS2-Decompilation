#include "common.h"
extern "C" u8 D_0084A2C0[];
struct C_0084A2C0 {
    f32 x, y, z;
    void* vt;
    C_0084A2C0() { vt = D_0084A2C0; }
    C_0084A2C0(const C_0084A2C0&);
    ~C_0084A2C0() { vt = D_0084A2C0; }
};
struct A { char b[0x10]; };
struct Res { s32 v; };
struct Elem { char pad[0x10]; char sub[0x20]; };
struct Tbl {
    char pad0[0x10];
    Elem* arr;
    char pad14[8];
    s8* flags;
};
struct Arg { char pad[0x30]; Tbl* t; };
struct Obj {
    char pad0[0x20];
    char v20[0x20];
    s32* idx;
    char pad44[8];
    s32 mode;
    s32 n;
    f32 f54;
    char pad58[8];
    char v60[0x10];
    char v70[0x10];
};
extern "C" u8 D_008198B0[];
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void* func_0024BDC0(void* a);
extern "C" C_0084A2C0 func_001DA790(void* a, void* b);
extern "C" f32 func_005189C0(s32 a);
extern "C" C_0084A2C0 func_0016F6D0(void* v, f32 s);
extern "C" C_0084A2C0 func_000ED300(void* a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" Elem* func_00545270(Tbl* t, s32 i);
extern "C" void func_001F17F0(A* a);
extern "C" void* func_00260800(A* a);
extern "C" void func_002607D0(void* a, void* b);
extern "C" void func_002607B0(A* a, void* s, int n);
extern "C" void func_00260740(A* a, A* b, A* c, A* d);
extern "C" void func_0025E880(A* a, Obj* o, A* b);
extern "C" void* func_00260730(void* s);
extern "C" f32 func_00260700(void* a, Obj* o);
extern "C" void func_002606A0(A* a, f32 f, void* b);
extern "C" void func_00260650(A* a, void* b, Obj* o);
extern "C" void func_002605E0(A* a, A* b, A* c);
extern "C" void func_0025E980(void* a, A* b, A* c);
extern "C" void func_001F1180(A* a, C_0084A2C0* v);
extern "C" void* func_00545E70(Tbl* t, s32 i, int f);
extern "C" Res func_00540D10(Obj* o, A* a, void* b, f32 f);
inline void helper(Obj* o, char* s, C_0084A2C0& b, Tbl* t, int i) {
            A f0;
            A e0;
            func_001F17F0(&e0);
            func_002607D0(func_00260800(&e0), D_008198B0);
            A d0;
            func_001F17F0(&d0);
            func_002607B0(&d0, s, 3);
            A c0;
            func_001F17F0(&c0);
            func_00260740(&c0, &e0, &d0, &d0);
            A b0;
            func_001F17F0(&b0);
            func_0025E880(&b0, o, &c0);
            func_002606A0(&b0, func_00260700(func_00260730(s), o), func_00260730(s));
            A a0;
            func_001F17F0(&a0);
            func_00260650(&a0, func_00260730(s), o);
            func_002605E0(&b0, &a0, &d0);
            func_0025E980(o->v20, &b0, &b0);
            func_001F1180(&f0, &b);
            func_00540D10(o, &f0, func_00545E70(t, o->idx[i], 1), o->f54);
}
extern "C" void ChkaLookAtIKChain_vfunc00(Obj* o, Arg* arg, void* p) {
    if (o->mode == 2) {
        C_0084A2C0 a;
        func_001F94C0(&a);
        C_0084A2C0 b = func_001DA790(func_0024BDC0(p), o->v60);
        Tbl* t = arg->t;
        s32 ang = 0;
        s32 step = 0x4000 / o->n;
        for (int i = 0; i < o->n; i++) {
            if (i < o->n - 1) ang += step; else ang += 0x4000;
            func_000DB420(&a, func_000ED300(o->v60, func_0016F6D0(o->v70, 0.19999999f * func_005189C0(ang))));
            func_000DB420(&b, func_001DA790(func_0024BDC0(p), &a));
            s32 k = o->idx[i];
            Elem* e;
            if (t->flags[k] & 2) e = func_00545270(t, k); else e = &t->arr[k];
            char* s = e->sub;
            helper(o, s, b, t, i);
        }
    }
}
/* ChkaLookAtIKChain_vfunc00 was func_0027CBE0 (address 0x0027CBE0); evidence: analysis/naming/names.csv */
