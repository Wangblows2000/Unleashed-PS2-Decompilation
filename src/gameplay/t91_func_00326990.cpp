#include "common.h"
struct O {
    char pad0[0x201];
    u8 idx;
    u8 v202;
    void func_00326AE0();
    void func_00326B30();
    void func_00326B60();
    void func_00326BB0();
    void func_00326CA0();
    void func_00326D10();
};
typedef void (O::*PM)();
extern "C" void func_00327420(O* o, u8 v);
extern "C" void func_003271A0(O* o);
extern "C" void GimEvilSpew_SendDamageToTarget(O* o);
extern "C" void func_00326990(O* o) {
    PM tab[6] = { &O::func_00326AE0, &O::func_00326B30, &O::func_00326B60, &O::func_00326BB0, &O::func_00326CA0, &O::func_00326D10 };
    (o->*tab[o->idx])();
    func_00327420(o, o->v202);
    func_003271A0(o);
    GimEvilSpew_SendDamageToTarget(o);
}
