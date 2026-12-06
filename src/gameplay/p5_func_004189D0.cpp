#include "common.h"
struct Vtx { f32 x, y; u32 c; f32 u, v; };
extern "C" {
extern u8 D_00873654;
extern u8 D_00873658;
extern f32 D_00873638;
extern f32 D_0087363C;
extern f32 D_00873640;
extern f32 D_00873644;
extern f32 D_00873648;
extern u32 D_0087364C;
extern u32 D_00873650;
extern Vtx D_008921F0[];
extern f32 D_008921F4[];
extern f32 D_008921FC[];
extern f32 D_00892200[];
extern f32 D_00892204[];
extern f32 D_00892208[];
extern f32 D_00892210[];
extern f32 D_00892214[];
extern f32 D_00892218[];
extern f32 D_0089221C[];
extern f32 D_00892224[];
extern f32 D_00892228[];
extern f32 D_0089222C[];
extern f32 D_00892230[];
extern f32 D_00892238[];
extern f32 D_0089223C[];
}
extern "C" void func_004189D0(f32 x, f32 y) {
    D_00873648 = 0.0f;
    D_0087364C = 0;
    D_00873640 = 50.0f;
    D_00873644 = 0.8f;
    D_00873650 = 90000;
    D_00873638 = x;
    D_00873654 = 0;
    D_00873658 = 0;
    D_0087363C = y;
    f32 size = 50.0f;
    f32 h = 0.5f * size;
    D_008921F0[0].x = x - h;
    D_008921F4[0] = y - h;
    D_00892204[0] = D_008921F0[0].x;
    D_00892208[0] = size + D_008921F4[0];
    D_00892218[0] = size + D_008921F0[0].x;
    D_0089221C[0] = D_008921F4[0];
    D_0089222C[0] = D_00892218[0];
    D_00892230[0] = D_00892208[0];
    for (s32 i = 0; i < 4; i++) D_008921F0[i].c = 0x2299FF00;
    D_008921FC[0] = 0.0f;
    D_00892200[0] = 0.0f;
    D_00892210[0] = 0.0f;
    D_00892214[0] = 1.0f;
    D_00892224[0] = 1.0f;
    D_00892228[0] = 0.0f;
    D_00892238[0] = 1.0f;
    D_0089223C[0] = 1.0f;
}
