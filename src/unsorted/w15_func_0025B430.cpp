// func_0025B430 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007A6A08[];
extern "C" u8 D_007CA0F0[];
extern "C" s32 func_000DEC80(void*);
extern "C" void func_000D9510(s32);
extern "C" void func_000D9530(void*);
extern "C" void func_001EF3E0(void*);
extern "C" s32 __dynamic_cast(void*, s32, void*, void*, s32);
extern "C" s32 func_000D9720(void*, s32, s32, s32, s32);
extern "C" s32 func_0025B430(u8* p0) {
    s32 r0 = func_000DEC80(p0);
    func_000D9510(r0);
    func_000D9530(p0 + 0x270);
    func_001EF3E0(p0);
    s32 r4 = __dynamic_cast(p0 + 0x110, 0, D_007A6A08, D_007CA0F0, 0);
    s32 r5 = func_000D9720(p0 + 0x80, r4, 0x305, 0, 1);
    return r5;
}
