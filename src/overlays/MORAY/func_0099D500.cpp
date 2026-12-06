#include "common.h"
struct U { u8 p0[0xCC]; f32 unkCC; u8 p1[0xA04 - 0xD0]; s32 unkA04; u8 p2[0xA84 - 0xA08]; s32 unkA84; };
struct T;
extern "C" U* func_00164070(T* s);
extern "C" void BossMoray_CStateFreeze_vfunc04_MORAY(T* s) {
    U* u = func_00164070(s);
    u->unkCC = 0.0f;
    u->unkA04 = 6;
    u->unkA84 = 0;
}
