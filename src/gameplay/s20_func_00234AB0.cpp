#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_00238560(void* a, f32 f, C_0084A2C0* v);
extern "C" C_0084A2C0 func_000DB420(char* p, C_0084A2C0* v);
extern "C" void func_00234AB0(char* self, char* o) {
    C_0084A2C0 a;
    func_001F94C0(&a);
    func_00238560(*(void**)(self + 0x120), *(f32*)(o + 0x10) / (*(f32*)(self + 0x1C0) * *(f32*)(self + 0x1C4)), &a);
    func_000DB420(o + 0x20, &a);
}
