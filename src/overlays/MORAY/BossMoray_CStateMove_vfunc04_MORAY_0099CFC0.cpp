#include "common.h"
struct U { u8 p0[0xCC]; f32 unkCC; u8 p1[0xA04 - 0xD0]; s32 unkA04; u8 p2[0xA84 - 0xA08]; s32 unkA84; };
struct T;
extern "C" U* func_00164070(T* s);
extern "C" void func_009885E0(U* u);
extern "C" void BossMoray_CStateMove_vfunc04_MORAY(T* s) {
    U* u = func_00164070(s);
    u->unkA04 = 3;
    u->unkA84 = 0;
    u->unkCC = 1.0f;
    func_009885E0(u);
}
