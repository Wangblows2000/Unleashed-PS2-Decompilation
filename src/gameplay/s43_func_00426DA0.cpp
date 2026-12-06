#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class UnkVirt_00426DA0 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_000DB420(void*, CVector*);
extern f32 D_00870060;
extern "C" void func_00426DA0(char* t) {
    { CVector a = func_001F9D00(t + 0xC0);
    CVector b = func_000DB420(t + 0x210, &a); }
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
