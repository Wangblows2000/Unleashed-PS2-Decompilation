#include "common.h"
struct T { s32 w0; s32 w4; s32 w8; s32 wC; };
struct A { s32 w0; u8 p[0xC]; T* w10; };
struct M { u8 p[0xD4]; f32 fD4; f32 fD8; };
struct S { u8 p[0xCEC]; u8 uCEC[4]; u8 q[0xDB8 - 0xCF0]; s32 wDB8; s32 wDBC; };
extern "C" s32 func_002F37E0(void*);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" M* func_002EFB60();
extern "C" void func_002F3740(T*, s32);
extern "C" void* D_00872F48;
extern "C" s32 func_0098F350(S* s, A* a) {
    if (s->wDB8 == 1) {
        a->w10->wC = func_002F37E0(s->uCEC);
        s32 t = a->w0;
        if (t == func_001ED750(D_00872F48, 0, 0)) a->w10->w8 = (s32)func_002EFB60()->fD4;
        else a->w10->w8 = 9999;
        func_002F3740(a->w10, 1);
        a->w10->w4 = 0;
    } else if (s->wDBC == 1) {
        a->w10->wC = func_002F37E0(s->uCEC);
        s32 t = a->w0;
        if (t == func_001ED750(D_00872F48, 0, 0)) a->w10->w8 = (s32)func_002EFB60()->fD8;
        else a->w10->w8 = 9999;
        func_002F3740(a->w10, 0);
        a->w10->w4 = 1;
    }
    return 1;
}
