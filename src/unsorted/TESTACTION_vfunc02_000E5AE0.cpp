// TESTACTION_vfunc02 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000FC870(void*);
extern "C" s32 func_000E5920();
extern "C" void func_000E53B0(s32);
extern "C" s32 func_000E59B0();
extern "C" void func_000D3100(s32);
extern "C" void func_000D9040(void*);
extern "C" s32 func_000E5B40(void*);
extern "C" s32 TESTACTION_vfunc02(u8* p0) {
    func_000FC870(p0);
    *(u32*)(p0 + 0x4) = 0;
    s32 r1 = func_000E5920();
    func_000E53B0(r1);
    s32 r3 = func_000E59B0();
    func_000D3100(r3);
    func_000D9040(p0);
    s32 r6 = func_000E5B40(p0);
    return r6;
}
/* TESTACTION_vfunc02 was func_000E5AE0 (address 0x000E5AE0); evidence: analysis/naming/names.csv */
