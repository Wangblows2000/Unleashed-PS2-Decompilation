#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void* func_00168CE0();
extern "C" CVector func_0016E680(void* a);
extern "C" CVector func_001F93C0(const CVector& a);
extern "C" CVector func_00183250(void* a);
extern "C" f32 func_001F93A0(const CVector& a);
extern "C" f32 func_001E3400(void* a);
extern "C" CVector func_0016F6D0(f32 f, const CVector& a);
extern "C" void func_001832D0(void* a, const CVector& b);
extern "C" int func_00396230() {
    void* s0 = func_00168CE0();
    CVector a = func_001F93C0(func_0016E680(s0));
    CVector b = func_00183250(s0);
    if (func_001F93A0(b) < 1.0f) {
        func_001832D0(s0, func_0016F6D0(func_001E3400(s0), a));
    } else {
        func_001832D0(s0, func_0016F6D0(func_001E3400(s0), func_001F93C0(b)));
    }
    return 1;
}
