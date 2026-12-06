#include "common.h"
struct U { u8 p0[0x994]; s32 unk994; u8 p1[0xAC0 - 0x998]; s32 unkAC0; u8 p2[0xF64 - 0xAC4]; s32 unkF64; u8 p3[0x11B4 - 0xF68]; s32 unk11B4; };
struct T { u8 p0[0x5C]; s32 unk5C; };
extern "C" U* func_00164070(T* s);
extern "C" void func_0023B100(U* u, s32 a, s32 b, s32 c);
extern "C" void BossEggLancer_CStateFootWorkQTE_vfunc04_LANCER(T* s) {
    U* u = func_00164070(s);
    s->unk5C = u->unk994;
    u->unkAC0 = 0;
    u->unk11B4 = 0;
    func_0023B100(u, 1, u->unkF64, 0);
}
