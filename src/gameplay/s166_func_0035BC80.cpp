#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M { f32 m[16]; };
extern "C" M func_0035BB30();
extern "C" void func_001FA590(void* out, const M& m, const C_0084A2C0& v);
extern "C" int func_0035BC80(void* self) {
    const M& m = func_0035BB30();
    func_001FA590(self, m, C_0084A2C0(0.0f, 0.0f, 0.0f));
    return 0;
}
