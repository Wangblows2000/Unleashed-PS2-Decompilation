#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" s32 D_0087393C;
extern "C" void func_004CB8B0(char* self, f32 x, s32 st) {
    *(s32*)(self + 0x90) = st;
    if (x > 0.0f) {
        *(s32*)(self + 0xB0) = 1;
        *(f32*)(self + 0xA8) = 0.0f;
        *(f32*)(self + 0xAC) = 1.0f / x;
        func_000DB420(self + 0x70, self + 0x50);
        func_000DB420(self + 0x80, self + 0x60);
    }
    if (*(s32*)(self + 0x90) == 5) {
        if (*(s32*)(self + 0xB4)) *(s32*)(self + 0x90) = 6;
        *(s32*)(self + 0xB4) = *(s32*)(self + 0xB4) ^ 1;
    }
    if (*(s32*)(self + 0x90) >= 5) D_0087393C = 1;
    else D_0087393C = 0;
}
