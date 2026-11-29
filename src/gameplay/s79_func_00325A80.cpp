#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001F92E0(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F93C0(void*);
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(void*, void*);
extern "C" f32 func_001F93A0(const C_0084A2C0&);
extern "C" f32 D_008708AC;
extern "C" void func_00325A80(char* s, f32 dt) {
    func_001F92E0(s + 0x20, *(C_0084A2C0*)(s + 0x30));
    func_001F92E0(s + 0x30, func_0016F6D0(dt, func_0016F6D0(D_008708AC, func_0016F6D0(*(f32*)(s + 4), func_001F93C0(s + 0x30)))));
    f32 a = *(f32*)(s + 0x40) + dt;
    *(f32*)(s + 0x40) = a;
    if (a >= 1.0f) *(f32*)(s + 0x40) = 1.0f;
    bool b = func_001F93A0(func_000ED2F0(s + 0x20, s + 0x10)) >= *(f32*)(s + 4);
    if (b) *(u8*)s = 2;
}
