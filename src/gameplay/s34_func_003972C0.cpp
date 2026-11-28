#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* a);
extern "C" s32 func_001F81F0(void* a, f32 f);
extern "C" void func_00397C60(void* a);
extern "C" void func_00398040(void* a);
extern "C" void func_00398210(void* a, s32 b);
extern "C" void func_003972C0(char* t) {
    s32 r;
    {
        C_0084A2C0 v = func_001F9D00(t + 0x1F0);
        r = func_001F81F0(&v, 1.0f);
    }
    if (r) {
        func_00397C60(t);
        func_00398040(t);
        func_00398210(t, 1);
        *(u8*)(t + 0x270) = 1;
        *(u8*)(t + 0x271) = 0;
    }
}
