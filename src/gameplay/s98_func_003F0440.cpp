#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct W { u32 d[4]; };
struct S { u32 d[8]; };
struct O { char pad[4]; u16 fl; char pad2[0x16C]; f32 t; s32 id; };
extern u8* D_00872F48;
extern S* D_00873234;
extern s8 D_00872CEC;
extern S D_0087C600;
extern W D_00891530;
extern "C" void func_001F9760(void* d, void* s);
extern "C" void func_001F9D70(void* d, void* s);
extern "C" void func_002AF3C0(S*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S* m, void (*d)(), W* b);
extern "C" void func_002AFA30(S*, s32, void*);
extern "C" void func_003F0440(u8* self, f32 dt) {
    C_0084A2C0 v;
    func_001F9760(&v, D_00872F48 + 0xF0);
    f32 t = *(f32*)(self + 0x170) - dt;
    *(f32*)(self + 0x170) = t;
    if (t <= 0.0f) {
        *(u16*)(self + 4) |= 1;
        return;
    }
    {
        func_001F9D70(self + 0xC0, &v);
        if (!D_00873234) {
            if (!D_00872CEC) {
                func_002AF3C0(&D_0087C600);
                func_00539F80(&D_0087C600, func_002AF400, &D_00891530);
                D_00872CEC = 1;
            }
            D_00873234 = &D_0087C600;
        }
        func_002AFA30(D_00873234, *(s32*)(self + 0x174), self + 0xC0);
    }
}
