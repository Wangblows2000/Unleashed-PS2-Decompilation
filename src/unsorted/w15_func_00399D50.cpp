// func_00399D50 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_00399DB0(s32);
extern "C" void func_00399D50(u8* p0, u8* p1) {
    f32 r0 = func_00399DB0(*(u16*)p1);
    *(f32*)p0 = r0;
    f32 r1 = func_00399DB0(*(u16*)(p1 + 0x2));
    *(f32*)(p0 + 0x4) = r1;
    f32 r2 = func_00399DB0(*(u16*)(p1 + 0x4));
    *(f32*)(p0 + 0x8) = r2;
    f32 r3 = func_00399DB0(*(u16*)(p1 + 0x6));
    *(f32*)(p0 + 0xC) = r3;
}
