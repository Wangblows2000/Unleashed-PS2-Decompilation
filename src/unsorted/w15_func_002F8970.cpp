// func_002F8970 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002F96C0(void*, f32, f32);
extern "C" s32 func_002F8970(u8* p0) {
    func_002F96C0(p0 + 0x60, *(f32*)(p0 + 0x9CC), *(f32*)(p0 + 0x9DC));
    func_002F96C0(p0 + 0x2B0, *(f32*)(p0 + 0x9D0), *(f32*)(p0 + 0x9E0));
    func_002F96C0(p0 + 0x500, *(f32*)(p0 + 0x9D4), 100.0f);
    s32 r3 = func_002F96C0(p0 + 0x750, *(f32*)(p0 + 0x9D8), 100.0f);
    return r3;
}
