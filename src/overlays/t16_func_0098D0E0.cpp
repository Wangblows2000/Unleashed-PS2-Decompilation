#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
struct O {
    u8 p0[0xA88]; s32 ua88; u8 p1[0xB10 - 0xA8C]; CVector_PHOENIX ub10; u8 p2[0x10]; f32 ub30;
    u8 p3[0xBB4 - 0xB34]; s32 ubb4; s32 ubb8; s32 ubbc; s32 ubc0; s32 ubc4; s32 ubc8;
    void func_0098AB70(); void func_0098AD50();
};
typedef void (O::*PM)();
extern "C" void func_00987130(O* s, const CVector_PHOENIX& v, f32 a, f32 b, f32 c);
extern "C" void func_0098D0E0(O* s) {
    PM tab[2] = { &O::func_0098AB70, &O::func_0098AD50 };
    (s->*tab[s->ubb4])();
    func_00987130(s, D_007C2DD0, 5.0f, 14.0f, 10.0f);
    f32 t = s->ub30 - 1.0f;
    s->ub30 = t;
    if (t <= 0.0f) {
        if (s->ubc4 == 0) {
            s->ubc8 = 1;
        } else {
            s->ubc8 = 0;
        }
        if (s->ubc4) {
            func_00984190(s->ub10, D_007C2DD0);
            s->ub30 = 0.0f;
            if (s->ua88 == 2) {
                s->ubbc = 3;
            } else {
                s->ubbc = 1;
            }
        }
    }
}
