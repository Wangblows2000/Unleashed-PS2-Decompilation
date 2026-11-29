#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* a, C_0084A2C0* b);
extern "C" void func_00407600(char* t) {
    t[0x4C] = 0;
    *(s32*)(t + 0x258) = -1;
    *(s32*)(t + 0x25C) = -1;
    {
        C_0084A2C0 v(0.0f, 0.0f, 0.0f);
        func_000DB420(t + 0x270, &v);
    }
    t[0x280] = 0;
    t[0x281] = 1;
    *(f32*)(t + 0x284) = 1.0f;
}
