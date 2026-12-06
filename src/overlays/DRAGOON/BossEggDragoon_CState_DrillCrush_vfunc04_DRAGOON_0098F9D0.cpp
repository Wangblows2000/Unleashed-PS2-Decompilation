#include "common.h"
struct U { u8 p0[0xF24]; s32 unkF24; };
struct T { u8 p0[0x5C]; s32 unk5C; s32 unk60; };
extern "C" void* D_00873260;
extern "C" U* func_00164070(T* s);
extern "C" void func_002C1A00(void* g, s32 a, s32 b);
extern "C" void BossEggDragoon_CState_DrillCrush_vfunc04_DRAGOON(T* s) {
    U* u = func_00164070(s);
    s->unk5C = 0;
    s->unk60 = 0;
    u->unkF24 = 0;
    func_002C1A00(D_00873260, 5, 1);
}
