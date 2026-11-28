#include "common.h"
struct G { u8 unk0[0x6E]; s16 unk6E; };
struct O { u8 unk0[0x121C]; s32 unk121C; };
extern G* D_00872CE8;
extern f32 D_00870468;
extern "C" void func_00279210(O*, s32);
extern "C" void func_00984210(O*, s32, s32, s32, f32);
extern "C" void func_009851F0(O*, f32);
extern "C" void func_00278B10(O*, f32, f32, f32);
extern "C" void func_00993DB0(O* s) {
    if (s->unk121C == 0) func_00279210(s, 1);
    if (D_00872CE8->unk6E > 0) {
        func_00984210(s, 0x1C, 1, 1, D_00870468);
        func_009851F0(s, 0.0f);
        func_00278B10(s, 2.5f, 2.5f, 2.5f);
    }
}
