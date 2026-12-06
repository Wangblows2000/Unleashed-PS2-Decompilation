#include "common.h"
struct U { u8 p0[0x994]; void* unk994; u8 p1[0xB68 - 0x998]; u8 unkB68[0xBB0 - 0xB68]; u8 unkBB0[0x1110 - 0xBB0]; s32 unk1110; };
struct T;
extern "C" U* func_00164070(T* s);
extern "C" void func_0048D690(void* p);
extern "C" void func_00490440(void* p);
extern "C" void func_00447B60(void* p);
extern "C" void BossEggLancer_CStateWideLaserAttack_vfunc06_LANCER(T* s) {
    U* u = func_00164070(s);
    func_0048D690(u->unkB68);
    func_00490440(u->unkBB0);
    func_00447B60(u->unk994);
    u->unk1110 = 0;
}
