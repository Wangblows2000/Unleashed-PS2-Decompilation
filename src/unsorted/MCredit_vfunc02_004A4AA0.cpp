// MCredit_vfunc02 (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_004A4A10(void*);
extern "C" void func_0023BC40(s32);
extern "C" void func_004A4B70(void*);
extern "C" void func_000FC870();
extern "C" s32 func_000E5920();
extern "C" void func_000E53B0(s32);
extern "C" s32 func_000E59B0();
extern "C" void func_000D3100(s32);
extern "C" void func_000D9040(void*);
extern "C" s32 func_000E5B40(void*);
extern "C" s32 MCredit_vfunc02(u8* p0) {
    s32 r0 = func_004A4A10(p0);
    func_0023BC40(r0);
    func_004A4B70(p0);
    func_000FC870();
    *(u32*)(p0 + 0x4) = 0;
    s32 r4 = func_000E5920();
    func_000E53B0(r4);
    s32 r6 = func_000E59B0();
    func_000D3100(r6);
    func_000D9040(p0);
    s32 r9 = func_000E5B40(p0);
    return r9;
}
/* MCredit_vfunc02 was func_004A4AA0 (address 0x004A4AA0); evidence: analysis/naming/names.csv */
