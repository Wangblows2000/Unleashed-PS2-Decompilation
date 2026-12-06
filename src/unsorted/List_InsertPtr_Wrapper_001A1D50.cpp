// List_InsertPtr_Wrapper (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 List_InsertPtr(void*, void*, void*, s32);
extern "C" s32 List_InsertPtr_Wrapper(u8* p0, s32 p1) {
    u32 l1C;
    u32 l18;
    l18 = (s32)(p0 + 0x4);
    s32 r0 = List_InsertPtr((u8*)&l1C, p0, (u8*)&l18, p1);
    return r0;
}
/* List_InsertPtr_Wrapper was func_001A1D50 (address 0x001A1D50); evidence: analysis/naming/names.csv */
