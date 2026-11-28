// func_0092A7D0 (PS2ROOT/BIN/ENM_DAY.BIN, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002F72F0(s32, s32, void*);
extern "C" void func_002F7670(s32, s32, s32, void*);
extern "C" void func_002F7D40(s32, void*, void*);
extern "C" s32 func_0023B010(void*, void*);
extern "C" s32 func_0092A7D0(u8* p0, s32 p1, s32 p2) {
    func_002F72F0(*(u32*)(p0 + 0x598), 1, p0);
    func_002F7670(*(u32*)(p0 + 0x598), p1, p2, p0);
    func_002F7D40(*(u32*)(p0 + 0x598), p0 + 0x4D0, p0);
    s32 r3 = func_0023B010(p0, p0 + 0x4D0);
    return r3;
}
