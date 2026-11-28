#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct Q { char pad[0x18]; f32 f; };
struct R { char pad[0xF8]; Q* q; };
extern R* D_008732BC;
extern C_0084A2C0 D_007A7090;
extern "C" C_0084A2C0 func_000DB420(void* self, const C_0084A2C0& v);
extern "C" void func_0037F180(char* self, int k) {
    *(int*)(self + 0xA48) = k;
    if (k) {
        C_0084A2C0 v(0.0f, D_008732BC->q->f, 0.0f);
        func_000DB420(self + 0xA90, v);
    } else {
        func_000DB420(self + 0xA90, D_007A7090);
    }
}
