#include "common.h"
extern "C" u8 D_008A4160[];
extern "C" u8 D_008A41A0[];
extern "C" u8 D_008A41E0[];
extern "C" u8 D_008A41F0[];
extern "C" u8 D_008A4200[];
extern "C" u8 D_008A4220[];
extern "C" void func_005362C0(void* dst, void* src);
extern "C" void func_005365B0(void* a, void* b, void* c);
extern "C" void func_005364D0(void* a, void* b, void* c);
extern "C" void func_00536960(s32 a, void* b, s32 c);
struct V16 { char b[16]; } __attribute__((aligned(16)));
extern "C" void func_00536740(void* p, u32 flags) {
    if (p == 0) {
        V16 t[4];
        u8* gA;
        u8* gB;
        gB = D_008A4220;
        gA = D_008A4160;
        void* m;
        if (flags & 1) {
            func_005362C0(&t[0], D_008A41E0);
            func_005362C0(&t[1], D_008A41F0);
            func_005362C0(&t[2], D_008A4200);
            m = &t[0];
        } else {
            m = D_008A41E0;
        }
        if (flags & 2) func_005365B0(gA, m, gB);
        else func_005364D0(gA, m, gB);
        if (!(flags & 4)) func_00536960(0x3F8, D_008A4160, 8);
    } else {
        func_00536960(0x3F8, p, 4);
        func_00536960(0x3FC, D_008A41A0, 4);
    }
}
