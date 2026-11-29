#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" void func_001F92E0(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_002726C0(void* a, const C_0084A2C0& p, const C_0084A2C0& d, s32 flag) {
    C_0084A2C0 v(p);
    func_001F92E0(&v, func_0016F6D0(0.14999999105930328f, d));
    if (flag == 0) func_001F92E0(&v, C_0084A2C0(0.0f, -1.5f, 0.0f));
    return v;
}
