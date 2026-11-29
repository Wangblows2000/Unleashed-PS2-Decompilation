#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct W { u32 d[4]; };
struct S { u32 d[8]; };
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
extern "C" s32 func_002AF780(S*, s32, void*, s32, s32);
extern "C" void func_003F02F0(u8* self) {
    C_0084A2C0 v;
    func_001F9760(&v, D_00872F48 + 0xF0);
    func_001F9D70(self + 0xC0, &v);
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00891530);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    *(s32*)(self + 0x174) = func_002AF780(D_00873234, 0xFE, self + 0xC0, 0, 0);
    *(f32*)(self + 0x170) = 3.0f;
}
