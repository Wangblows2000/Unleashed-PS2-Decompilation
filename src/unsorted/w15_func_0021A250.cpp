// func_0021A250 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" s32 func_000FEAD0(void*, void*);
extern "C" s32 func_0021A250(u8* p0, u8* p1) {
    *(u32*)p0 = *(u32*)p1;
    CsdmRCPtr_Assign(p0 + 0x4, p1 + 0x4);
    s32 r1 = func_000FEAD0(p0 + 0xC, p1 + 0xC);
    return r1;
}
