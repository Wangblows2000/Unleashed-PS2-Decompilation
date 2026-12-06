#include "common.h"
struct T { u8 p0[0x5C]; s32 unk5C; };
extern "C" s32 func_00164070(T* s);
extern "C" void BossEggBeetleMissile_CStateReady_vfunc04_BEETLE(T* s) {
    s->unk5C = func_00164070(s);
}
