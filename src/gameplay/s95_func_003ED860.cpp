#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001FA620(void* p, const C_0084A2C0& a);
extern "C" C_0084A2C0 func_000DB420(void* self, const C_0084A2C0& a);
extern "C" void func_001F94C0(C_0084A2C0* o);
extern "C" s32 func_003ED9E0(void* self, C_0084A2C0* o);
extern "C" s32 func_003ED860(char* self, char* o) {
    func_000DB420(self, func_001FA620(o + 0x80, C_0084A2C0(1.0f, 0.0f, 0.0f)));
    C_0084A2C0 c;
    func_001F94C0(&c);
    if (func_003ED9E0(self, &c)) {
        *(s32*)(self + 0x10) = 1;
        return 1;
    }
    return 0;
}
