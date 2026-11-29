#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct R00323D80 { char b[0x40]; };
extern "C" R00323D80 func_00323C30(void*);
extern "C" void func_001FA590(void*, const R00323D80&, const C_0084A2C0&);
extern "C" s32 func_00323D80(void* self, void* x) {
    const R00323D80& r = func_00323C30(x);
    func_001FA590(self, r, C_0084A2C0(0.0f, 0.0f, 0.0f));
    return 0;
}
