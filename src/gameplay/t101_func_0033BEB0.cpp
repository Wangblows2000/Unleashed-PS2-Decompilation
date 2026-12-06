#include "common.h"
struct T { char p0[0x58]; s32 f58; char p5C[0x160]; char f1BC[0x18]; void* f1D4; };
struct L { char b[8]; };
extern "C" char* D_00872F48;
extern "C" u8 D_0087F7B0[];
extern "C" char D_007D51D0[];
extern "C" char D_007D51E0[];
extern "C" char D_007D5418[];
extern "C" void CVectorSq_Construct(void*);
extern "C" s32 func_001ED7D0(void*, s32, s32);
extern "C" void func_00219E90(void*, void*, void*, void*);
extern "C" void func_003173C0(void*, void*);
extern "C" void CVectorSq_Destruct(void*, s32);
extern "C" s32 func_0010D340(void*);
extern "C" s32 func_0010D300(void*);
extern "C" f32 func_00317410(void*);
extern "C" void func_00348710(void*, f32, f32, s32, s32, s32);
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DAA0(void*);
extern "C" void func_00348E40(void*, f32, s32, s32);
extern "C" void func_00348BB0(void*, f32, s32, s32);
extern f32 D_00871A28;
extern f32 D_00871A2C;
extern f32 D_00871A30;
extern f32 D_00871A34;
extern "C" void func_0033BEB0(T* t) {
    L l;
    s32 n;
    s32 on;
    CVectorSq_Construct(&l);
    on = func_001ED7D0(D_00872F48, 0, 0) != 0;
    if (!on) {
        L a;
        func_00219E90(&a, t->f1BC, D_007D51D0, D_007D5418);
        func_003173C0(&l, &a);
        CVectorSq_Destruct(&a, -1);
    } else {
        L b;
        func_00219E90(&b, t->f1BC, D_007D51E0, D_007D5418);
        func_003173C0(&l, &b);
        CVectorSq_Destruct(&b, -1);
    }
    n = t->f58 - 1;
    if (func_0010D340(D_0087F7B0) || func_0010D300(D_0087F7B0)) n = 0;
    func_00348710(t->f1D4, 256.0f, func_00317410(&l), on, n, 1);
    long c = func_0047DAA0(func_0047D8A0());
    if (!c) {
        func_00348E40(t->f1D4, D_00871A28, on, n);
        func_00348BB0(t->f1D4, D_00871A2C, on, n);
    } else {
        func_00348E40(t->f1D4, D_00871A30, on, n);
        func_00348BB0(t->f1D4, D_00871A34, on, n);
    }
    CVectorSq_Destruct(&l, -1);
}
