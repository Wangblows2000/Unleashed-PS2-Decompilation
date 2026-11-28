// func_00326AE0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00327B20(void*, s32);
extern "C" void func_00326AE0(u8* p0) {
    func_00327B20(p0, 0);
    func_00327B20(p0, 1);
    *(u8*)(p0 + 0x202) = 0;
    *(u32*)(p0 + 0x208) = 0;
    *(u32*)(p0 + 0x204) = 0x3F000000;
    *(u8*)(p0 + 0x201) = (*(u8*)(p0 + 0x201) + 1);
}
