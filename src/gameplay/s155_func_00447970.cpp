#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" void func_00238560(void* a, f32 f, C_0084A2C0* b);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_001F9310(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F93A0(C_0084A2C0& a);
extern "C" f32 D_00870468;
extern "C" void func_00447970(char* self) {
    C_0084A2C0 c0;
    C_0084A2C0 b0;
    C_0084A2C0 a0;
    C_0084A2C0 v90;
    C_0084A2C0 v80;
    func_00238560(*(void**)self, *(f32*)(self + 0xA0), &c0);
    func_00238560(*(void**)self, 0.5f + *(f32*)(self + 0xA0), &b0);
    func_000DB420(a0, func_000ED2F0(b0, c0));
    func_000DB420(v90, func_000ED2F0(*(C_0084A2C0*)(self + 0x90), c0));
    func_000DB420(v80, func_001F9310(a0, v90));
    f32 r = func_001F93A0(v90);
    if (v80.y > 0.0f) r = r * -1.0f;
    f32 c = *(f32*)(self + 0x20);
    *(f32*)(self + 0x20) = c + D_00870468 * (r - c);
}
