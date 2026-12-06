#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_00188910(void*);
extern "C" CVector func_001835D0(void*);
extern "C" f32 func_001F9300(CVector*, CVector*);
extern "C" CVector func_0016F6E0(f32, CVector*);
extern "C" CVector func_0016F6D0(f32, CVector*);
extern "C" CVector func_000DB420(void*, CVector*);
extern "C" void func_001F94C0(void*);
struct S { char pad[0x284]; u8 b; char pad2[0x29B]; char sub[1]; };
extern "C" void func_001868E0(S* self, f32* p) {
    if (self->b) {
        CVector a = func_00188910(self);
        CVector b = func_001835D0(self);
        CVector c = func_001835D0(self);
        CVector d = func_0016F6E0(-func_001F9300(&a, &b), &c);
        CVector e = func_0016F6D0(*p, &d);
        func_000DB420(self->sub, &e);
    } else {
        func_001F94C0(self->sub);
    }
}
