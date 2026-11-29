#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o);
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
inline C_0084A2C0::C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
extern "C" f32 func_00518920(void* p);
extern "C" f32 func_005189C0(void* p);
extern "C" void func_001F94D0(void* v, f32 s);
extern "C" void func_001F92E0(void* v, void* a);
extern "C" C_0084A2C0 func_002FA090(void* in, void* p, f32 s) {
    f32 a = func_00518920(p);
    f32 b = func_005189C0(p);
    C_0084A2C0 v(b, 0.0f, a);
    func_001F94D0(&v, s);
    func_001F92E0(&v, in);
    return v;
}
