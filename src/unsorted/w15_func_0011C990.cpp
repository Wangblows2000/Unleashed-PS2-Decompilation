// func_0011C990 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00157790(void*, s32);
extern "C" void func_00116B60(void*, s32);
extern "C" s32 func_0011C990(u8* p0) {
    u8* r0 = func_00157790(p0, (*(u32*)(p0 + 0x34) + 1));
    func_00116B60(p0, ((*(u32*)r0 ^ 0x1000001) != 0));
    return 0;
}
