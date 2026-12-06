// func_003F5830 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F5810[];
extern "C" void func_004D60B0(s32, s32, s32, s32);
extern "C" void BasicString_AssignCStr(void*, void*);
extern "C" void func_003F5830(u8* p0, s32 p1) {
    func_004D60B0(*(u32*)(p0 + 0x88), p1, p1, p1);
    BasicString_AssignCStr(p0 + 0xCC, D_007F5810);
    *(u32*)((*(u8**)(p0 + 0x88)) + 0x4BC) = 0x3F000000;
}
