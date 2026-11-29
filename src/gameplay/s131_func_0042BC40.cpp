#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; };
struct W { f32 a, b, c, d; };
extern "C" Q D_007C2DC0;
extern "C" f32 D_00870060;
extern "C" void func_003FDCF0(void*);
extern "C" int func_001F8060(void*);
extern "C" void func_001F7510(int, Q*);
extern "C" void func_001F8B20(W*, C_0084A2C0*, f32);
extern "C" void func_001F8830(Q*, W*);
extern "C" void func_0042BC40(char* self) {
    func_003FDCF0(self);
    Q q = D_007C2DC0;
    func_001F7510(func_001F8060(self), &q);
    {
        W t;
        C_0084A2C0 a(0.0f, 1.0f, 0.0f);
        func_001F8B20(&t, &a, D_00870060 * *(f32*)(self + 0x1C0));
        func_001F8830(&q, &t);
    }
    {
        W t;
        C_0084A2C0 a(1.0f, 0.0f, 0.0f);
        func_001F8B20(&t, &a, D_00870060 * *(f32*)(self + 0x1BC));
        func_001F8830(&q, &t);
    }
    *(Q*)(self + 0x260) = q;
}
