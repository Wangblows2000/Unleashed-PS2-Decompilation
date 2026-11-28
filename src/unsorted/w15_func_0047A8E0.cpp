// func_0047A8E0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_004063F0(void*, f32);
extern "C" s32 func_00406FB0(void*, f32);
extern "C" s32 func_0047A8E0(u8* p0) {
    func_004063F0(p0 + 0x220, *(f32*)(p0 + 0x190));
    s32 r1 = func_00406FB0(p0 + 0x400, *(f32*)(p0 + 0x190));
    return r1;
}
