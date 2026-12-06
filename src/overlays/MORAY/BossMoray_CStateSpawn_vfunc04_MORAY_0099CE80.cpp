#include "common.h"
struct U { u8 p0[0xCC]; f32 unkCC; u8 p1[0xA04 - 0xD0]; s32 unkA04; u8 p2[0xA84 - 0xA08]; s32 unkA84; };
extern "C" U* func_00164070(void* s);
extern "C" void func_009862B0(U* u, s32 v);
extern "C" void func_00988390(U* u);
extern "C" void BossMoray_CStateSpawn_vfunc04_MORAY(void* s) {
    U* u = func_00164070(s);
    u->unkA04 = 0;
    u->unkA84 = 0;
    func_009862B0(u, 1);
    u->unkCC = 1.0f;
    func_00988390(u);
}
