#include "common.h"
struct T { s32 f0, f4, f8; };
extern T D_007F81F0;
extern s8 D_00873664;
extern void* D_008732D0;
extern "C" T* func_002F9540(void*);
extern "C" void func_0024F110(T*, s8);
extern "C" void func_003D36F0(s32, void*);
extern "C" void func_003D3A20(s32, void*, s32);
extern "C" void func_003D3890(s32, void*);
extern "C" void func_004E3820();
extern "C" void func_002F8A00();
extern "C" void func_0041B9C0(s32 idx, void* a, void* b, s32 c, s8 n) {
    if (!D_00873664) {
        D_007F81F0.f0 = 0;
        D_007F81F0.f4 = 0;
        D_007F81F0.f8 = 0;
        D_00873664 = 1;
    }
    T* e;
    if (!D_008732D0) {
        e = &D_007F81F0;
    } else {
        T* tab = func_002F9540(D_008732D0);
        if (!tab) e = &D_007F81F0;
        else e = &tab[idx];
    }
    T loc;
    loc.f0 = e->f0;
    loc.f4 = e->f4;
    loc.f8 = e->f8;
    if (n > 0) func_0024F110(&loc, n);
    if (e->f4 > 0) func_003D36F0(loc.f4, a);
    if (e->f0 > 0) func_003D3A20(loc.f0, a, 1);
    if (e->f8 > 0) func_003D3890(loc.f8, a);
    if (!c) {
        func_004E3820();
        func_002F8A00();
    }
}
