#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
struct O {
    u8 p0[0xA88]; s32 ua88; u8 p1[0xB10 - 0xA8C]; CVector_PHOENIX ub10;
    void func_0098C700(); void func_0098CD70(); void func_0098D9A0(); void func_0098DB10(); void func_0098E4F0();
};
typedef void (O::*PM)();
extern "C" void func_00998800(O* s) {
    PM tab[5] = { &O::func_0098C700, &O::func_0098CD70, &O::func_0098D9A0, &O::func_0098DB10, &O::func_0098E4F0 };
    (s->*tab[s->ua88])();
    func_00984190(s->ub10, D_007C2DD0);
}
