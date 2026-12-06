// NNhkMotionObject_vfunc02 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000DBE10(void*);
extern "C" void func_0029E480(void*, s32);
extern "C" s32 Heap_Alloc(s32, s32, s32, s32);
extern "C" s32 func_0051CF00(s32, s32);
extern "C" s32 NNhkMotionObject_vfunc02(u8* p0, s32 p1) {
    func_000DBE10(p0);
    func_0029E480(p0 + 0x7C, p1);
    s32 r2 = Heap_Alloc(((s32)(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 1) + *(u32*)((*(u8**)(p0 + 0x4)) + 0x28)) << 4), 0, 0, 0);
    *(u32*)(p0 + 0x1C) = r2;
    s32 r3 = func_0051CF00(r2, *(u32*)(p0 + 0x4));
    return r3;
}
/* NNhkMotionObject_vfunc02 was func_0025EC10 (address 0x0025EC10); evidence: analysis/naming/names.csv */
