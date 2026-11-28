// func_00525FE0 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0076B5F0[];
extern "C" u8 D_0076B5F4[];
extern "C" u8 D_0076B5F8[];
extern "C" u8 D_0076B5FC[];
extern "C" u8 D_0076B600[];
extern "C" u8 D_0076B604[];
extern "C" u8 D_0076B608[];
extern "C" u8 D_0076B6DC[];
extern "C" f32 D_008728B4;
extern "C" void func_00525FE0(u8* p0, u8* p1, f32 f0) {
    *(f32*)D_0076B5F0 = *(f32*)p0;
    *(f32*)D_0076B5F4 = *(f32*)(p0 + 0x4);
    *(f32*)D_0076B5F8 = *(f32*)(p0 + 0x8);
    *(f32*)D_0076B5FC = *(f32*)(p0 + 0xC);
    *(f32*)D_0076B600 = *(f32*)p1;
    *(f32*)D_0076B604 = *(f32*)(p1 + 0x4);
    *(f32*)D_0076B608 = *(f32*)(p1 + 0x8);
    *(f32*)D_0076B6DC = (128.0f * *(f32*)(p0 + 0xC));
    D_008728B4 = f0;
}
