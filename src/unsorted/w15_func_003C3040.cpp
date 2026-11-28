// func_003C3040 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00520C60(void*, void*);
extern "C" void func_00518850(void*, void*, f32, f32, f32);
extern "C" s32 func_005188F0(void*, void*);
extern "C" s32 func_003C3040(u8* p0) {
    func_00520C60(p0 + 0x1F0, p0 + 0x184);
    func_00518850(p0 + 0x1F0, p0 + 0x1F0, *(f32*)(p0 + 0x1BC), *(f32*)(p0 + 0x1C0), *(f32*)(p0 + 0x1C4));
    s32 r2 = func_005188F0(p0 + 0x1F0, p0 + 0x178);
    return r2;
}
