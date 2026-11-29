#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" void* func_00164070(void* s);
extern "C" C_0084A2C0 func_0016DE60(void* p);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F93A0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0& v, f32 f);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" f32 func_00164080(void* s);
extern "C" void func_00695820(char* s) {
    C_0084A2C0 a = func_0016DE60(func_00164070(s));
    C_0084A2C0 b(*(C_0084A2C0*)(s + 0x70));
    f32 k = func_001F93A0(func_000ED2F0(b, a));
    k /= 42.0f;
    func_000DB420(s + 0xD0, func_0016F6F0(func_000ED2F0(b, a), k));
    *(f32*)(s + 0xA0) = k;
    *(f32*)(s + 0xA4) = func_00164080(s);
}
