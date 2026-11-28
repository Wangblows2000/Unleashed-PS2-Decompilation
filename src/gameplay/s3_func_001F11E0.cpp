#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" void func_0016F6D0(void*, C_0084A2C0*, f32);
extern "C" int func_001F11E0(void* a, f32* v) {
    C_0084A2C0 l(v[0], v[1], v[2]);
    func_0016F6D0(a, &l, 1.0f);
    return 0;
}
