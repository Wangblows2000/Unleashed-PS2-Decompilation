#include "common.h"
extern "C" char* D_00872F48;
extern "C" f32 D_00871A54;
extern "C" f32 D_00871A58;
extern "C" u32 D_00871A5C;
extern "C" f32 D_00871A68;
extern "C" char* D_00871A50;
extern "C" u8 D_00871A84;
extern "C" char D_007D5060[];
extern "C" char D_007D5158[];
extern "C" u32 func_001EE370(void* p);
extern "C" f32 func_001EE390(void* p, u32 i);
extern "C" s32 func_00332250(void* p, int i);
extern "C" s32 func_00332470(void* p, int i);
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_00218D20(void* p, char* a, char* b, char* s);
extern "C" void func_00333E10(char* self) {
    if (*(f32*)(self + 0x11C) < *(f32*)(self + 0x120)) return;
    u32 n = func_001EE370(D_00872F48);
    u32 total = 0;
    for (u32 i = 0; i < n; i++) {
        f32 t = D_00871A58 * D_00871A54;
        f32 v = func_001EE390(D_00872F48, i);
        v = (t <= v) ? t - D_00871A68 : v;
        u32 ms;
        if (D_00871A58 * D_00871A54 <= v) {
            ms = 999;
        } else {
            u32 s = (u32)v;
            ms = (u32)(1000.0f * (v - (f32)s));
        }
        total += ms;
    }
    char buf[32];
    u32 r = total % D_00871A5C;
    s32 a = func_00332250(self, 0);
    func_00681230(buf, D_00871A50, func_00332470(self, 0), a, r);
    func_00218D20(self + 0x1A4, D_007D5060, D_007D5158, buf);
    if (D_00871A84) {
        if (func_00332470(self, 1)) {
            func_00681230(buf, D_00871A50, 0x3B, 0x3B, 0x3E7);
            func_00218D20(self + 0x1A4, D_007D5060, D_007D5158, buf);
        }
    }
}
