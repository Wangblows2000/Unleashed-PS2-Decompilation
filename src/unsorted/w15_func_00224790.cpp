// func_00224790 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002247F0(void*);
extern "C" void SquirrelObject_Construct(void*);
extern "C" u8* func_00224790(u8* p0, s32 p1, s32 p2) {
    s32 r0 = func_002247F0(p0);
    *(u32*)p0 = r0;
    *(u32*)(p0 + 0x4) = p1;
    SquirrelObject_Construct(p0 + 0x8);
    *(u32*)(p0 + 0x14) = p2;
    return p0;
}
