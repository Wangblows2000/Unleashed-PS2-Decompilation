#include "common.h"
struct Tab { s32 n0; s32 idx; u64 v[1]; };
extern "C" u64 D_008728A8;
extern "C" u64 D_00768CA8[];
extern "C" Tab D_00768C80;
extern "C" s32 D_00873E08;
extern "C" s32 D_00873E24;
extern "C" s32 D_00873E14;
extern "C" s32 D_00873E0C;
extern "C" u32 D_0089CD20[];
extern "C" char D_0089C6E0[];
extern "C" char D_0089CC30[];
struct B40 { char b[0x40]; };
struct B20 { char b[0x20]; };
extern "C" void* func_005371A0(s32 a);
extern "C" void func_00538270(void* p, s32 i, s32 r, u64 v);
extern "C" void func_005381A0(void* p, s32 a, s32 n);
extern "C" void func_005371B0(void* p);
extern "C" void Matrix4_Multiply(B40* t, void* a, void* b);
extern "C" void func_00536A60(s32 a, B40* t);
extern "C" void func_00536110(u32 a);
extern "C" void func_005363E0(B20* t, s32 a, s32 b);
extern "C" void func_00536410(B20* t);
extern "C" void func_00526820(f32* c, s32 mode) {
    B40 t;
    B20 u;
    void* p;
    s32 i = 0;
    p = func_005371A0(0);
    if (mode == 1) {
        D_00873E08 = 0x40;
        func_00538270(p, i++, 0x42, D_008728A8);
    } else {
        D_00873E08 = 0;
    }
    func_00538270(p, i++, 0x1A, 0);
    func_00538270(p, i++, 0x47, D_00768CA8[0]);
    func_00538270(p, i++, 0x4E, ((u64*)&D_00768C80)[D_00768C80.idx + 1]);
    func_005381A0(p, -1, i);
    func_005371B0((u64*)p + (i * 2 + 2));
    Matrix4_Multiply(&t, D_0089C6E0, D_0089CC30);
    func_00536A60(1, &t);
    D_0089CD20[0] = (u32)(255.0f * c[0]);
    D_0089CD20[1] = (u32)(255.0f * c[1]);
    D_0089CD20[2] = (u32)(255.0f * c[2]);
    D_0089CD20[3] = (u32)(128.0f * c[3]);
    func_00536110(0x8000001C);
    func_005363E0(&u, D_00873E08 | 8 | D_00873E24, 0);
    func_00536410(&u);
    D_00873E14 = 0;
    D_00873E0C = 1;
}
