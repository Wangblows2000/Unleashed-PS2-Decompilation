#include "common.h"
struct U {
    u8 p0[0x994];
    s32 unk994;
    u8 p998[0xC20 - 0x998];
    f32 unkC20, unkC24, unkC28;
    u8 pC2C[0xCE8 - 0xC2C];
    s32 unkCE8, unkCEC, unkCF0;
    u8 pCF4[0xD08 - 0xCF4];
    f32 unkD08;
    u8 pD0C[0xF24 - 0xD0C];
    s32 unkF24;
};
struct T {
    u8 p0[0x5C];
    s32 unk5C;
    s32 unk60;
    u8 p64[0x4];
    s32 unk68;
    f32 unk6C;
    s32 unk70;
};
extern "C" U* func_00164070(T* s);
extern "C" void BossEggDragoon_CState_Ice_vfunc04_DRAGOON(T* s) {
    U* u = func_00164070(s);
    s->unk5C = 0;
    u->unkF24 = 1;
    s->unk60 = 0;
    s32 a[3] = { u->unkCE8, u->unkCEC, u->unkCF0 };
    s->unk68 = a[u->unk994];
    f32 b[3] = { u->unkC20, u->unkC24, u->unkC28 };
    s->unk6C = u->unkD08 * b[u->unk994];
    s->unk70 = 1;
}
