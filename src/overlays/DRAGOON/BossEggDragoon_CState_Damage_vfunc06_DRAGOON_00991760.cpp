#include "common.h"
struct U { u8 p0[0x994]; s32 unk994; };
extern "C" U* func_00164070(void* s);
extern "C" void func_009860B0(U* u, s32 a);
extern "C" void func_00989770(U* u, s32 a);
extern "C" void BossEggDragoon_CState_Damage_vfunc06_DRAGOON(void* s) {
    U* u = func_00164070(s);
    if (!(u->unk994 == 2 ? 1 : 0)) {
        func_009860B0(u, 0xBD);
        func_00989770(u, 2);
    }
}
