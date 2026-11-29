#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" void* func_00168CE0(void* p);
extern "C" s32 func_00182E50(void* p);
extern "C" C_0084A2C0 func_0016E610(void* p);
extern "C" f32 func_001F9300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0& v, f32 f);
extern "C" void func_001F92F0(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_00483BA0(void* x, const C_0084A2C0& v) {
    void* p = func_00168CE0(x);
    if (func_00182E50(p)) {
        C_0084A2C0 a = func_0016E610(p);
        C_0084A2C0 b(v);
        f32 d = func_001F9300(b, a);
        C_0084A2C0 c = func_0016F6E0(a, d);
        func_001F92F0(b, c);
        return b;
    }
    return v;
}
