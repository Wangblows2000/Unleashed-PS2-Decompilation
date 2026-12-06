// MDebugSelect_vfunc00 (SLUS_218.46, 172 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007A6CD8[];
extern "C" void func_000E5AD0(void*);
extern "C" void func_000D8FB0(void*);
extern "C" s32 func_000E5A40();
extern "C" void func_000E1750(s32);
extern "C" void func_000E1BB0(s32, s32);
extern "C" void func_000D68D0();
extern "C" s32 func_000DECC0();
extern "C" void func_0029DFE0(s32, void*);
extern "C" void func_000D9180(void*);
extern "C" s32 func_000E59B0();
extern "C" void DisplayerListArray_Create(s32);
extern "C" s32 func_000E5920();
extern "C" void func_000E5300(s32);
extern "C" void func_000E52E0(s32);
extern "C" void MDebugSelect_vfunc00(u8* p0) {
    func_000E5AD0(p0);
    func_000D8FB0(p0);
    s32 r2 = func_000E5A40();
    func_000E1750(r2);
    s32 r4 = func_000E5A40();
    func_000E1BB0(r4, 0);
    func_000D68D0();
    s32 r7 = func_000DECC0();
    func_0029DFE0(r7, D_007A6CD8);
    func_000D9180(p0);
    s32 r10 = func_000E59B0();
    DisplayerListArray_Create(r10);
    s32 r12 = func_000E5920();
    func_000E5300(r12);
    s32 r14 = func_000E5920();
    func_000E52E0(r14);
    *(u32*)(p0 + 0x4) = 0;
}
/* MDebugSelect_vfunc00 was func_000F21B0 (address 0x000F21B0); evidence: analysis/naming/names.csv */
