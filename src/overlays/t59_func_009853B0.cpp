#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector_GAIA_1ST {
public:
    f32 x, y, z;
    CVector_GAIA_1ST() { func_001F94C0(this); }
    virtual ~CVector_GAIA_1ST() {}
};
struct S { u8 pad[0xEDC]; s32 t[1][3]; };
extern "C" void func_00985680(S*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, s32, s32);
extern "C" void func_003F8F70(s32, f32, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, s32);
extern "C" void func_009853B0(S* s, s32 n) {
    CVector_GAIA_1ST a, b, c, d;
    for (s32 i = 0; i < 3; i++) {
        func_00985680(s, &a, &b, &c, &d, n, i);
        func_003F8F70(s->t[n][i], 3.0f, &a, &b, &c, &d, 1);
    }
}
