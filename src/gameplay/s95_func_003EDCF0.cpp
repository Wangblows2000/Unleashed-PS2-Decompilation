#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" f32 func_001F96E0(void* a, void* b);
extern "C" C_0084A2C0 func_0016F6E0(f32 f, void* p);
extern "C" void func_001F92F0(C_0084A2C0* a, const C_0084A2C0& b);
extern "C" void func_001F92E0(void* a, const C_0084A2C0& b);
extern "C" void func_003EDCF0(char* self, void* a1) {
    if (*(s32*)(self + 0x20) > 0) {
        C_0084A2C0 acc(0.0f, 0.0f, 0.0f);
        s32 i = 0;
        goto test;
    body:
        {
            char* p = self + (i << 4);
            f32 d = func_001F96E0(a1, p);
            if (d < 0.0f) {
                func_001F92F0(&acc, func_0016F6E0(d, p));
            }
        }
        i++;
    test:
        if (i < *(s32*)(self + 0x20)) goto body;
        func_001F92E0(a1, acc);
    }
}
