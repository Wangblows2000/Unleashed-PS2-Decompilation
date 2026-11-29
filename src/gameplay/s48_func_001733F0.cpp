#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" void* func_00170A40();
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" f32 func_0017F480(void*);
extern "C" void func_00172120(void*, C_0084A2C0*, f32);
extern "C" void func_00187B60(void*);
extern "C" void func_00187980(void*);
extern "C" void func_00170090(void*);
extern "C" void func_00183F10(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_001701F0(void*, f32, s32);
extern "C" void func_001733F0(void* self) {
    void* p = func_00170A40();
    {
        C_0084A2C0 v = func_00183250(p);
        func_00172120(self, &v, func_0017F480(p));
    }
    func_00187B60(p);
    func_00187980(p);
    func_00170090(self);
    func_00183F10(p);
    f32 f = func_0017F480(p);
    func_001701F0(self, f, ((func_001856C0(p, 0x12) != 0) ^ 1));
}
