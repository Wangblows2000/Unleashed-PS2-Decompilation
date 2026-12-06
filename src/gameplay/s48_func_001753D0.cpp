#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" void* func_00175BB0();
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" CVector func_00183720(void*);
extern "C" CVector func_0016FF70(CVector*);
extern "C" CVector func_0016F6D0(CVector*, f32);
extern "C" void func_00183560(void*, CVector*);
extern "C" void func_00175B40(void*);
extern "C" void func_001753D0(void* self) {
    void* p = func_00175BB0();
    func_001873A0(p, func_0017F480(p), 0.0f);
    {
    CVector a = func_00183720(p);
    CVector b = func_0016FF70(&a);
    CVector c = func_0016F6D0(&b, 10.0f);
    CVector d = func_0016F6D0(&c, func_0017F480(p));
    func_00183560(p, &d);
    }
    func_00175B40(self);
}
