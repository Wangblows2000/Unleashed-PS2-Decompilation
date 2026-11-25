#include "common.h"
struct G { u8 p0[0x34]; s32 unk34; u8 p1[8]; u8 unk40[0xE0]; u8 unk120[4]; };
extern "C" G* D_00872F48;
extern "C" void func_001ECC90(G* g, s32 a);
extern "C" void func_001FA490(void* a, void* b);
extern "C" f32 func_001F7DE0();
extern "C" void func_001EE310(G* g, f32 v);
extern "C" void func_0099A7E0() {
    G* g = D_00872F48;
    g->unk34 = 1;
    func_001ECC90(g, 0);
    func_001FA490(D_00872F48->unk40, D_00872F48->unk120);
    g = D_00872F48;
    func_001EE310(g, func_001F7DE0());
}
