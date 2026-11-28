// func_004C8330 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008731D0;
extern "C" u8* func_00164070(void*);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_00188DC0(void*, s32);
extern "C" void func_004A0400(void*, s32);
extern "C" void func_00185AB0(void*, f32);
extern "C" f32 func_0016E3B0(void*);
extern "C" void func_004C8330(u8* p0) {
    u8* r0 = func_00164070(p0);
    func_0016E2C0(r0, 6);
    func_00188DC0(r0, D_008731D0);
    func_004A0400(r0, 0);
    *(u32*)(r0 + 0x1430) = 0;
    func_00185AB0(r0, -1.0f);
    *(u32*)(p0 + 0x70) = -1;
    *(u8*)(p0 + 0x74) = 0;
    f32 r5 = func_0016E3B0(r0);
    *(f32*)(p0 + 0x68) = r5;
}
