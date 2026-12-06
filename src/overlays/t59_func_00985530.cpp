#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector_GAIA_1ST {
public:
    f32 x, y, z;
    CVector_GAIA_1ST() { func_001F94C0(this); }
    virtual ~CVector_GAIA_1ST() {}
};
struct T { u8 pad[0x18]; s32 on; };
struct S { u8 pad[0xEDC]; T* t[2][3]; };
extern "C" void func_00985680(S*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, s32, s32);
extern "C" void func_003F9040(T*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*, CVector_GAIA_1ST*);
extern "C" void func_003F8F20(T*, f32);
extern "C" void func_00985530(S* s, f32 f) {
    CVector_GAIA_1ST a, b, c, d;
    for (s32 n = 0; n < 2; n++) {
        for (s32 i = 0; i < 3; i++) {
            if (s->t[n][i]->on) {
                func_00985680(s, &a, &b, &c, &d, n, i);
                func_003F9040(s->t[n][i], &a, &b, &c, &d);
                func_003F8F20(s->t[n][i], f);
            }
        }
    }
}
