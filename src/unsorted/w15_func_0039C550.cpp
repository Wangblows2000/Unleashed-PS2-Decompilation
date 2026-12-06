// NNOptMotionObject_vfunc02 (SLUS_218.46, 168 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000DBE10(void*);
extern "C" s32 Heap_Alloc(s32, s32, s32, s32);
extern "C" s32 func_0051CF00(s32, s32);
extern "C" s32 NNOptMotionObject_vfunc02(u8* p0) {
    func_000DBE10(p0);
    s32 r1 = Heap_Alloc(((s32)(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 1) + *(u32*)((*(u8**)(p0 + 0x4)) + 0x28)) << 4), 0, 0, 0);
    *(u32*)(p0 + 0xF0) = r1;
    s32 r2 = Heap_Alloc(((s32)(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 1) + *(u32*)((*(u8**)(p0 + 0x4)) + 0x28)) << 4), 0, 0, 0);
    *(u32*)(p0 + 0xF4) = r2;
    s32 r3 = Heap_Alloc(((s32)(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 1) + *(u32*)((*(u8**)(p0 + 0x4)) + 0x28)) << 4), 0, 0, 0);
    *(u32*)(p0 + 0xF8) = r3;
    s32 r4 = func_0051CF00(*(u32*)(p0 + 0xF0), *(u32*)(p0 + 0x4));
    return r4;
}
/* NNOptMotionObject_vfunc02 was func_0039C550 (address 0x0039C550); evidence: analysis/naming/names.csv */
