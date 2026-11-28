// func_00364FA0 (SLUS_218.46, 144 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00365180(void*, s32, s32);
extern "C" void func_003684D0(void*, s32);
extern "C" void func_0036D050(void*, s32);
extern "C" void func_0036D190(void*, s32);
extern "C" void func_00370F50(void*);
extern "C" void func_00368F70(void*, s32);
extern "C" s32 func_0036BAB0(void*);
extern "C" s32 func_00364FA0(u8* p0) {
    *(u8*)((p0 + 0x10000) + -0x5FF8) = 1;
    *(u32*)((p0 + 0x10000) + -0x5FF4) = 6;
    *(u16*)((p0 + 0x10000) + -0x5FCA) = 1;
    func_00365180(p0, 6, 1);
    func_003684D0(p0, 8);
    func_0036D050(p0, 0);
    func_0036D190(p0, 0);
    func_00370F50(p0);
    func_00368F70(p0, 0);
    s32 r6 = func_0036BAB0(p0);
    return r6;
}
