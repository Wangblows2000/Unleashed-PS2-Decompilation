#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class UnkVirt_00426DA0 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
extern f32 D_00870060;
extern "C" void func_00426DA0(char* t) {
    { C_0084A2C0 a = func_001F9D00(t + 0xC0);
    C_0084A2C0 b = func_000DB420(t + 0x210, &a); }
    *(f32*)(t + 0x220) = 0;
    *(f32*)(t + 0x224) = 0;
    f32 z = 0.0f;
    f32 w = *(f32*)(t + 0x1A0);
    if (w != z) {
        f32 r = ((UnkVirt_00426DA0*)t)->v1();
        *(f32*)(t + 0x228) = D_00870060 * ((360.0f / *(f32*)(t + 0x1A0)) * r);
    } else {
        *(f32*)(t + 0x228) = z;
    }
}
