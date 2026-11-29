#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" void* func_00175BB0();
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" C_0084A2C0 func_00183720(void*);
extern "C" C_0084A2C0 func_0016FF70(C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6D0(C_0084A2C0*, f32);
extern "C" void func_00183560(void*, C_0084A2C0*);
extern "C" void func_00175B40(void*);
extern "C" void func_001753D0(void* self) {
    void* p = func_00175BB0();
    func_001873A0(p, func_0017F480(p), 0.0f);
    {
    C_0084A2C0 a = func_00183720(p);
    C_0084A2C0 b = func_0016FF70(&a);
    C_0084A2C0 c = func_0016F6D0(&b, 10.0f);
    C_0084A2C0 d = func_0016F6D0(&c, func_0017F480(p));
    func_00183560(p, &d);
    }
    func_00175B40(self);
}
