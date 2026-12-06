// func_009195C0 (PS2ROOT/BIN/ENM_DAY.BIN, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001FA490(void*);
extern "C" void func_001FA500(void*, void*, void*);
extern "C" void Matrix4_Multiply_InPlace(void*, void*);
extern "C" s32 func_0023B040(void*, s32, void*);
extern "C" s32 func_009195C0(u8* p0) {
    u32 l20[16];
    func_001FA490(p0 + 0x1F0);
    func_001FA500((u8*)&l20, p0 + 0x1F0, p0 + 0x230);
    Matrix4_Multiply_InPlace((u8*)&l20, p0 + 0x270);
    s32 r3 = func_0023B040(p0, *(u32*)(p0 + 0x2F0), (u8*)&l20);
    return r3;
}
