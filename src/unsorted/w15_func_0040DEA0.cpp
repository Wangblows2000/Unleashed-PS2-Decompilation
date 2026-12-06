// MSave_vfunc00 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000D9180(void*);
extern "C" s32 func_000E59B0();
extern "C" void DisplayerListArray_Create(s32);
extern "C" s32 func_000FC820();
extern "C" s32 func_000E5920();
extern "C" void func_000E5300(s32);
extern "C" void func_000E52F0(s32, s32);
extern "C" s32 func_00364F90();
extern "C" s32 func_00365180(s32);
extern "C" s32 MSave_vfunc00(u8* p0) {
    func_000D9180(p0);
    *(u32*)(p0 + 0x14) = 0;
    s32 r1 = func_000E59B0();
    DisplayerListArray_Create(r1);
    s32 r3 = func_000FC820();
    *(u32*)(p0 + 0xC) = r3;
    s32 r4 = func_000E5920();
    func_000E5300(r4);
    s32 r6 = func_000E5920();
    func_000E52F0(r6, 2);
    s32 r8 = func_00364F90();
    s32 r9 = func_00365180(r8);
    return r9;
}
/* MSave_vfunc00 was func_0040DEA0 (address 0x0040DEA0); evidence: analysis/naming/names.csv */
