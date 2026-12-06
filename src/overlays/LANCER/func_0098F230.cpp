#include "common.h"
struct U { u8 p0[0xF64]; s32 unkF64; };
struct T;
extern "C" U* func_00164070(T* s);
extern "C" void func_0023B100(U* u, s32 a, s32 b, s32 c);
extern "C" void BossEggLancer_CStateRockDamage_vfunc06_LANCER(T* s) {
    U* u = func_00164070(s);
    func_0023B100(u, 0, u->unkF64, 0);
}
