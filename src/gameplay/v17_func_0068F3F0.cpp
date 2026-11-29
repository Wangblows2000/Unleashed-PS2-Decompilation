/*
 * func_0068F3F0 -- SLUS_218.46, 0x0068F3F0, 832 bytes. Names are placeholders.
 * Four-level state machine: byte array at +0x20 (level 1 = +0x21), sub-step counter at +0x90.
 * Inlined singleton getter for the object at 0x00874A00 (guard byte 0x00872C2C, pointer 0x00873264).
 */
#include "common.h"
extern "C" char D_00874A00[];
extern "C" char D_008B4040[];
extern "C" char* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* chain);
extern "C" void func_00505020(int a, int b);
extern "C" void func_002C4C60(int a, int b, int c);
extern "C" void func_000FD460(void* p, int a, int b, int c, int d);
extern "C" s32 func_000FD610(void* p);
extern "C" s32 func_000FD720(void* p);
extern "C" char* func_000FDA10(void* p, int a);
extern "C" void func_000FD190(void* p);
extern "C" void func_0068E3D0(void* p, int a, void* b);
extern "C" s32 func_0068E480(void* p);
extern "C" s32 func_00501410();
extern "C" char D_0082E980[];
extern "C" void* func_000D6BD0(int n);
extern "C" void* func_003457F0(void* p, void* o);
extern "C" void func_00345A40(void* p, void* q);

static inline char* inst() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_008B4040);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}

struct S {
    char pad0[0x20];
    u8 st[4];
    char pad24[0x4];
    s32 f28;
    s32 f2C;
    char f30[0x2C];
    void* f5C;
    void* f60;
    char f64[0x2C];
    u8 sub;
    bool step0() {
        switch (sub) {
        case 0:
            func_000FD460(f64, 0x1273, 0xB, 0, 0);
            sub++;
            break;
        case 1:
            if (func_000FD610(f64) && func_000FD720(f64)) {
                func_00505020(*(int*)(inst() + 0xC), 3);
                int v = *(int*)(func_000FDA10(f64, 0) + 0x14);
                func_002C4C60(*(int*)(inst() + 0x4), 1, v);
                func_000FD190(f64);
                sub++;
            }
            break;
        case 2:
            return true;
        }
        return false;
    }
    void change(int lv, u8 v) {
        for (int i = lv; i < 4; i++) st[i] = 0;
        st[lv] = v;
    }
};

extern "C" void func_0068F3F0(S* s) {
    switch (s->st[1]) {
    case 0:
        if (s->step0()) s->change(1, 1);
        break;
    case 1: {
        func_0068E3D0(s->f60, 0xB, D_0082E980);
        s32 r = func_00501410();
        s->f28 = r;
        if (r != 2) s->f2C = 2;
        else s->f2C = 0;
        s->change(1, 2);
        break;
    }
    case 2:
        if (func_0068E480(s->f60)) s->change(1, 3);
        break;
    case 3:
        func_000FD460(s->f30, 0x21, 0xB, 0, 0);
        s->change(1, 4);
        break;
    case 4:
        if (func_000FD610(s->f30) && func_000FD720(s->f30)) {
            void* p = func_000D6BD0(0xD0);
            if (p) p = func_003457F0(p, s);
            s->f5C = p;
            func_00345A40(p, s->f30);
            s->change(0, 1);
        }
        break;
    }
}
