#include "common.h"
struct Vtx { f32 x, y; u32 c; f32 u, v; };
extern "C" {
extern u8 D_00873630;
extern f32 D_00873638;
extern f32 D_0087363C;
extern f32 D_00873640;
extern f32 D_00873648;
extern f32 D_008700B0;
extern char D_00892190[];

extern f32 D_008921F0[];
extern f32 D_008921F4[];
extern u32 D_008921F8[];
extern f32 D_00892204[];
extern f32 D_00892208[];
extern u32 D_0089220C[];
extern f32 D_00892218[];
extern f32 D_0089221C[];
extern u32 D_00892220[];
extern f32 D_0089222C[];
extern f32 D_00892230[];
extern u32 D_00892234[];
void func_000DAB50(void*);
void func_00525660(s32);
void func_00525710(s32, s32, s32, s32);
void* func_000DA3B0(void*);
void func_005256E0(void*, s32);
void func_00525760(s32, s32);
void func_00525A30(f32, s32, Vtx*, s32);
void func_00525EC0();
}
extern "C" void func_00418AE0() {
    if (!D_00873630) return;
    f32 size = D_00873640;
    f32 cx = D_00873638;
    f32 cy = D_0087363C;
    func_000DAB50(D_00892190);
    func_00525660(0);
    func_00525710(0, 0, 0, 0);
    for (s32 i = 0; i < 2; i++) {
        func_005256E0(func_000DA3B0(D_00892190), i);
        if (i != 0) size = size * D_008700B0;
        f32 h = 0.5f * size;
        D_008921F0[0] = cx - h;
        D_008921F4[0] = cy - h;
        D_00892204[0] = D_008921F0[0];
        D_00892208[0] = size + D_008921F4[0];
        D_00892218[0] = size + D_008921F0[0];
        D_0089221C[0] = D_008921F4[0];
        D_0089222C[0] = D_00892218[0];
        D_00892230[0] = D_00892208[0];
        D_008921F8[0] = D_0089220C[0] = D_00892220[0] = D_00892234[0] = 0xFFFFFF00;
        u32 a = (u32)(255.0f * D_00873648);
        D_008921F8[0] |= D_0089220C[0] |= D_00892220[0] |= D_00892234[0] |= a;
        func_00525760(2, 1);
        func_00525A30(-1.0f, 1, (Vtx*)D_008921F0, 4);
        func_00525EC0();
    }
}
