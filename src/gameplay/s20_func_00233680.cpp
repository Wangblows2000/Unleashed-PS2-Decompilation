#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
extern "C" f32 func_00238B10(void* a, void* b, f32 f);
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_00238560(void* a, f32 f, C_0084A2C0* v);
extern "C" C_0084A2C0 func_000ED2F0(C_0084A2C0* v, void* p);
extern "C" f32 func_001F93A0(C_0084A2C0* v);
extern "C" void func_00233680(char* self, char* o) {
    f32 t = func_00238B10(*(void**)(self + 0x120), o + 0x10, 1.0f);
    C_0084A2C0 a;
    func_001F94C0(&a);
    func_00238560(*(void**)(self + 0x120), t, &a);
    *(f32*)(o + 0x24) = t;
    C_0084A2C0 b = func_000ED2F0(&a, o + 0x10);
    *(f32*)(o + 0x20) = func_001F93A0(&b);
}
