#include "common.h"
extern "C" void func_00160900(void* a, void* b, void* c, s32 d);
extern "C" void func_0015E8F0(void* a, s32 n);
extern "C" void func_0015F480(void* a, s32 n);
extern "C" void func_0015F6F0(void* a, s32 n, f32 v);
extern "C" void func_0015F6E0(void* a, s32 n);
extern "C" char D_007669E0[];
extern "C" s32 D_00872698;
extern "C" void func_0049A970(void* self, char* o, void* b) {
    func_00160900(o + 0x150, b, D_007669E0, D_00872698);
    func_0015E8F0(o, 0xC);
    func_0015F480(o, 0); func_0015F480(o, 1); func_0015F480(o, 2); func_0015F480(o, 3);
    func_0015F480(o, 4); func_0015F480(o, 5); func_0015F480(o, 6); func_0015F480(o, 7);
    func_0015F480(o, 8); func_0015F480(o, 9); func_0015F480(o, 10); func_0015F480(o, 11);
    func_0015F6F0(o, 0, 0.15f);
    func_0015F6F0(o, 1, 0.2f); func_0015F6F0(o, 2, 0.2f); func_0015F6F0(o, 3, 0.2f); func_0015F6F0(o, 4, 0.2f);
    func_0015F6E0(o, 5); func_0015F6E0(o, 6); func_0015F6E0(o, 7); func_0015F6E0(o, 8);
    func_0015F6E0(o, 9); func_0015F6E0(o, 10); func_0015F6E0(o, 11);
}
