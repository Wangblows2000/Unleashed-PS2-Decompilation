#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_00188910(void*);
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" f32 func_001F9300(C_0084A2C0*, C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6E0(f32, C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6D0(f32, C_0084A2C0*);
extern "C" C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
extern "C" void func_001F94C0(void*);
struct S { char pad[0x284]; u8 b; char pad2[0x29B]; char sub[1]; };
extern "C" void func_001868E0(S* self, f32* p) {
    if (self->b) {
        C_0084A2C0 a = func_00188910(self);
        C_0084A2C0 b = func_001835D0(self);
        C_0084A2C0 c = func_001835D0(self);
        C_0084A2C0 d = func_0016F6E0(-func_001F9300(&a, &b), &c);
        C_0084A2C0 e = func_0016F6D0(*p, &d);
        func_000DB420(self->sub, &e);
    } else {
        func_001F94C0(self->sub);
    }
}
