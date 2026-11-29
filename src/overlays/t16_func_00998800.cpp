#include "common.h"
class C_0086BA78 {
public:
    f32 x, y, z;
    virtual ~C_0086BA78() {}
};
extern "C" C_0086BA78 D_007C2DD0;
extern "C" C_0086BA78 func_00984190(C_0086BA78& a, const C_0086BA78& b);
struct O {
    u8 p0[0xA88]; s32 ua88; u8 p1[0xB10 - 0xA8C]; C_0086BA78 ub10;
    void func_0098C700(); void func_0098CD70(); void func_0098D9A0(); void func_0098DB10(); void func_0098E4F0();
};
typedef void (O::*PM)();
extern "C" void func_00998800(O* s) {
    PM tab[5] = { &O::func_0098C700, &O::func_0098CD70, &O::func_0098D9A0, &O::func_0098DB10, &O::func_0098E4F0 };
    (s->*tab[s->ua88])();
    func_00984190(s->ub10, D_007C2DD0);
}
