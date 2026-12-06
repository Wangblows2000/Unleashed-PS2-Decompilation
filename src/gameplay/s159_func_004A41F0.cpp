#include "common.h"
struct S23 { char pad[0x20]; };
extern S23 D_00880E70;
extern S23* D_008730B0;
extern s8 D_008730B4;
extern char D_008982D0[];
extern "C" void func_00218440(void*);
extern "C" void MovieManager_Construct(S23*);
extern "C" void MovieManager_Destruct();
extern "C" void func_00539F80(S23*, void (*)(), void*);
extern "C" int func_0023C0C0(S23*, int);
extern "C" void func_00217220(void*);
extern "C" int func_004A4430(void*);
extern "C" void func_004A4700(void*);
extern "C" void func_004A4490(void*);
extern "C" int func_004A44C0(void*);
extern "C" int func_004A4750(void*);
extern "C" void func_004A4550(void*);
extern "C" void func_004A41F0(char* self, f32 dt) {
    if (!*(u8*)(self + 0x18)) return;
    if (!*(u8*)(self + 0x29)) return;
    func_00218440(self + 0x9C);
    if (!D_008730B0) {
        if (!D_008730B4) {
            MovieManager_Construct(&D_00880E70);
            func_00539F80(&D_00880E70, MovieManager_Destruct, D_008982D0);
            D_008730B4 = 1;
        }
        D_008730B0 = &D_00880E70;
    }
    *(f32*)(self + 0x1C) = (f32)(func_0023C0C0(D_008730B0, 0) * 60 / 10);
    if (*(f32*)(self + 0xB4)) *(f32*)(self + 0xB4) = *(f32*)(self + 0xB4) + dt;
    if (60.0f < *(f32*)(self + 0xB4)) {
        *(int*)(self + 0xB4) = 0;
        func_00217220(self + 0x9C);
    }
    if (*(int*)(self + 0x24) != -1) {
        if (!*(u8*)(self + 0x28)) {
            if (!(u8)func_004A4430(self)) {
                func_004A4700(self);
                *(u8*)(self + 0x28) = 1;
                func_004A4490(self);
                if ((u8)func_004A44C0(self) == 1) return;
            }
        }
        if (func_004A4750(self)) {
            func_004A4490(self);
            if ((u8)func_004A44C0(self) == 1) return;
        }
        if (func_004A4430(self)) {
            if (*(u8*)(self + 0x28) == 1) {
                func_004A4550(self);
                *(u8*)(self + 0x28) = 0;
            }
        }
    }
}
