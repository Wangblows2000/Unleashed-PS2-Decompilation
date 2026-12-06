// func_000E1670 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void CPadControl_Construct();
extern "C" void CPadControl_Destruct();
extern "C" void __construct_array(void*, void*, void*, s32, s32);
extern "C" void func_000E1400(void*);
extern "C" void func_000E1750(void*);
extern "C" u8* func_000E1670(u8* p0) {
    __construct_array(p0, (u8*)CPadControl_Construct, (u8*)CPadControl_Destruct, 0x300, 4);
    *(u32*)(p0 + 0xCFC) = -1;
    *(u8*)(p0 + 0xD00) = 0;
    *(u8*)(p0 + 0xD01) = 0;
    *(u8*)(p0 + 0xD02) = 0;
    func_000E1400(p0 + 0xC04);
    func_000E1750(p0);
    return p0;
}
