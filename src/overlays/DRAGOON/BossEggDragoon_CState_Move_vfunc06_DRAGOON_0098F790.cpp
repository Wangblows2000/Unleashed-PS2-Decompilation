#include "common.h"
struct O { u8 unk0[0xF84]; f32 unkF84; };
extern f32 D_00872B60; extern f32 D_00872B64;
extern f32 D_0099A0B8[];
extern "C" O* func_00164070();
extern "C" void func_00989770(O*, s32);
extern "C" void func_00989590(O*, s32, s32, s32, s32);
extern "C" void BossEggDragoon_CState_Move_vfunc06_DRAGOON() {
    O* s = func_00164070();
    func_00989770(s, 0);
    func_00989770(s, 1);
    f32 tbl[2];
    tbl[0] = D_00872B60;
    tbl[1] = D_00872B64;
    u8 i = (s->unkF84 <= D_0099A0B8[0]);
    func_00989590(s, ((s32*)tbl)[i], 1, 0, 0);
    func_00989590(s, 0x1024AE, 1, 1, 0);
}
