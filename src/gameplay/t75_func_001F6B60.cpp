#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& s) { func_001F9760(this, &s); }
    virtual ~C_0084A2C0() {}
};
extern "C" void* func_00170A40(void* a);
extern "C" s32 func_00182E50(void* p);
extern "C" C_0084A2C0 func_0016E610(void* p);
extern "C" f32 func_001F9300(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0& v, f32 s);
extern "C" void func_001F92F0(C_0084A2C0* a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_001F6B60(void* a, const C_0084A2C0& v) {
    void* p = func_00170A40(a);
    if (func_00182E50(p)) {
        C_0084A2C0 n = func_0016E610(p);
        C_0084A2C0 r(v);
        const C_0084A2C0& d = func_0016F6E0(n, func_001F9300(&r, &n));
        func_001F92F0(&r, d);
        return r;
    }
    return v;
}
