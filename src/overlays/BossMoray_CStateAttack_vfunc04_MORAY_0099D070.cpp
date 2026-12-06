#include "common.h"
class O {
public:
    u8 p0[0xCC]; f32 fCC; u8 pD0[0xA04 - 0xD0]; s32 wA04; u8 pA08[0xA84 - 0xA08]; s32 wA84;
    u8 pA88[0xCF0 - 0xA88]; u32 wCF0;
    void func_00989070(); void func_0098A830(); void func_0098B8B0(); void func_0098BE60();
};
typedef void (O::*PM)();
extern "C" O* func_00164070();
extern "C" void BossMoray_CStateAttack_vfunc04_MORAY() {
    O* s = func_00164070();
    PM tab[4] = { &O::func_00989070, &O::func_0098A830, &O::func_0098B8B0, &O::func_0098BE60 };
    s->wA04 = 4;
    s->wA84 = 0;
    s->fCC = 1.0f;
    (s->*tab[s->wCF0])();
}
