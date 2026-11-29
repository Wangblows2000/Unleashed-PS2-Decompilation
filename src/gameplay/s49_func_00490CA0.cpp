#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" char* func_00164070(char*);
extern "C" char* func_0016E100(char*);
extern "C" f32 func_001646F0(char*);
extern "C" C_0084A2C0 func_0016F6D0(f32, C_0084A2C0&);
extern "C" void func_0016E840(char*, C_0084A2C0&);
extern "C" void func_00490CA0(char* self) {
    char* a = func_00164070(self);
    char* p = func_0016E100(func_00164070(self));
    C_0084A2C0 v(*(f32*)(p + 0x94), *(f32*)(p + 0x98), 0.0f);
    f32 r = func_001646F0(self);
    C_0084A2C0 w = func_0016F6D0(r, v);
    func_0016E840(a, w);
}
