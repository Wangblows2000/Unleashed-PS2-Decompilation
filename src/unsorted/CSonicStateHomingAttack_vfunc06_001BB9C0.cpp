// CSonicStateHomingAttack_vfunc06 (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008731CC;
extern "C" u8* func_00164070(s32);
extern "C" void func_002D6320(void*, s32);
extern "C" void func_001871F0(void*);
extern "C" void func_00188E80(void*, s32);
extern "C" void func_001856E0(void*, s32);
extern "C" void func_00185C20(void*);
extern "C" s32 func_001E80D0(void*);
extern "C" s32 CSonicStateHomingAttack_vfunc06(s32 p0) {
    u8* r0 = func_00164070(p0);
    func_002D6320(r0 + 0x3FC, 5);
    func_002D6320(r0 + 0x3FC, 0x10);
    func_001871F0(r0);
    func_00188E80(r0, D_008731CC);
    func_001856E0(r0, 0x19);
    func_00185C20(r0);
    s32 r7 = func_001E80D0(r0);
    return r7;
}
/* CSonicStateHomingAttack_vfunc06 was func_001BB9C0 (address 0x001BB9C0); evidence: analysis/naming/names.csv */
