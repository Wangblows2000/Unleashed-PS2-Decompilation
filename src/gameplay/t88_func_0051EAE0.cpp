#include "common.h"
struct T { char pad[0x1C]; u8 lo:3; u8 f:2; u8 hi:3; char pad2[0x30 - 0x1D]; };
struct P { u16 a; u16 b; u16 c; u16 d; };
extern T D_0089C0E0[2];
extern "C" u8 D_0076B810[];
extern "C" u8 D_0076B890[];
extern "C" void func_00535360(T* t, void* data, P* p, s32 a, s32 b, s32 c);
extern "C" void func_0051EAE0(void* a, void* b) {
    P p;
    if (a == 0) {
        p.a = 0x6008;
        p.c = 8;
        p.d = 8;
        p.b = 0;
        func_00535360(&D_0089C0E0[0], D_0076B810, &p, 0, 0, 0);
    } else {
        func_00535360(&D_0089C0E0[0], a, 0, 0, 0, 0);
    }
    D_0089C0E0[0].f = 0;
    if (b == 0) {
        p.a = 0x6009;
        p.c = 8;
        p.d = 8;
        p.b = 0;
        func_00535360(&D_0089C0E0[1], D_0076B890, &p, 0, 0, 0);
    } else {
        func_00535360(&D_0089C0E0[1], b, 0, 0, 0, 0);
    }
    D_0089C0E0[1].f = 0;
}
