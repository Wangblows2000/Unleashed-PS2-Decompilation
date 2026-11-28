// func_00250FF0 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002676A0(void*, s32);
extern "C" s32 func_00250FF0(u8* p0, u8* p1) {
    func_002676A0(p0 + 0xA50, *(u32*)(p1 + 0x10));
    return 1;
}
