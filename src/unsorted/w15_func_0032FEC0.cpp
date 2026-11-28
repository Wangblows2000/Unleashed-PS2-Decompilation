// func_0032FEC0 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00164070(void*);
extern "C" void func_002D62C0(void*, s32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_00176D50(void*);
extern "C" f32 func_0016E3B0(void*);
extern "C" void func_0032FEC0(u8* p0) {
    u8* r0 = func_00164070(p0);
    func_002D62C0(r0 + 0x3FC, 0xC);
    func_0016E2C0(r0, 1);
    func_00176D50(p0);
    *(u8*)(p0 + 0x70) = 1;
    f32 r4 = func_0016E3B0(r0);
    *(f32*)(p0 + 0x74) = r4;
}
