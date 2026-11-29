#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_00168CE0();
extern "C" C_0084A2C0 func_0016E680(void* a);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& a);
extern "C" C_0084A2C0 func_00183250(void* a);
extern "C" f32 func_001F93A0(const C_0084A2C0& a);
extern "C" f32 func_001E3400(void* a);
extern "C" C_0084A2C0 func_0016F6D0(f32 f, const C_0084A2C0& a);
extern "C" void func_001832D0(void* a, const C_0084A2C0& b);
extern "C" int func_00396230() {
    void* s0 = func_00168CE0();
    C_0084A2C0 a = func_001F93C0(func_0016E680(s0));
    C_0084A2C0 b = func_00183250(s0);
    if (func_001F93A0(b) < 1.0f) {
        func_001832D0(s0, func_0016F6D0(func_001E3400(s0), a));
    } else {
        func_001832D0(s0, func_0016F6D0(func_001E3400(s0), func_001F93C0(b)));
    }
    return 1;
}
