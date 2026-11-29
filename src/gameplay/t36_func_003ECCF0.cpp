#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_003ECCF0(char* in) {
    C_0084A2C0 t(*(f32*)(in + 8), 0.0f, *(f32*)(in + 0xC));
    return t;
}
