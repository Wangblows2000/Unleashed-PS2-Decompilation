// func_00225270 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00109CA0(void*);
extern "C" void func_00226080(void*);
extern "C" u8* func_00225270(u8* p0) {
    func_00109CA0(p0);
    func_00226080(p0 + 0xC);
    func_00109CA0(p0 + 0x18);
    *(u32*)(p0 + 0x28) = 8;
    *(u32*)(p0 + 0x2C) = 0;
    *(u32*)(p0 + 0x30) = 0;
    *(u32*)(p0 + 0x34) = 0;
    *(u32*)(p0 + 0x24) = 0;
    return p0;
}
