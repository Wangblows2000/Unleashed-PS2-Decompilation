// func_0025AE30 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00851710[];
extern "C" u8 D_00851740[];
extern "C" s32 func_000E5920(void*);
extern "C" s32 func_000E5540(s32, s32);
extern "C" void func_0025AF70(void*, s32);
extern "C" void func_0025AF20(void*);
extern "C" void func_000DA100(void*);
extern "C" u8* func_0025AE30(u8* p0) {
    s32 r0 = func_000E5920(p0);
    s32 r1 = func_000E5540(r0, 6);
    func_0025AF70(p0, r1);
    *(void**)(p0 + 0x1C) = D_00851710;
    *(void**)(p0 + 0x48) = D_00851740;
    func_0025AF20(p0 + 0x110);
    func_000DA100(p0 + 0x270);
    *(u32*)(p0 + 0x288) = 0;
    *(u32*)(p0 + 0x28C) = 0;
    *(u32*)(p0 + 0x290) = 0x3F800000;
    *(u32*)(p0 + 0x294) = 0;
    return p0;
}
