#include "common.h"
struct T { u8 p0[0x60]; s32 unk60; u8 p1[4]; void* unk68; };
extern "C" void* func_00164070(T* s);
extern "C" void func_00447FE0(void* a, s32 b, s32 c, f32 d);
extern "C" void func_00447B60(void* a);
extern "C" void func_0098DF30(T* s, s32 a);
extern "C" void BossEggLancer_CStateDrillAttack_vfunc06_LANCER(T* s) {
    func_00164070(s);
    func_00447FE0(s->unk68, s->unk60, 0, 0.0f);
    func_00447B60(s->unk68);
    func_0098DF30(s, 2);
}
