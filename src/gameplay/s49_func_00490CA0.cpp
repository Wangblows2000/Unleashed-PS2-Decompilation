#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" char* func_00164070(char*);
extern "C" char* func_0016E100(char*);
extern "C" f32 func_001646F0(char*);
extern "C" CVector func_0016F6D0(f32, CVector&);
extern "C" void func_0016E840(char*, CVector&);
extern "C" void func_00490CA0(char* self) {
    char* a = func_00164070(self);
    char* p = func_0016E100(func_00164070(self));
    CVector v(*(f32*)(p + 0x94), *(f32*)(p + 0x98), 0.0f);
    f32 r = func_001646F0(self);
    CVector w = func_0016F6D0(r, v);
    func_0016E840(a, w);
}
