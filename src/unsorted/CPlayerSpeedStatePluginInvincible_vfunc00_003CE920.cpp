// CPlayerSpeedStatePluginInvincible_vfunc00 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00168CE0(void*);
extern "C" void func_001856D0(s32, s32);
extern "C" f32 func_0018FDA0(s32);
extern "C" f32 func_00168CF0(void*);
extern "C" void func_0016EF00(s32);
extern "C" void CPlayerSpeedStatePluginInvincible_vfunc00(u8* p0) {
    s32 r0 = func_00168CE0(p0);
    func_001856D0(r0, 0x21);
    f32 r2 = func_0018FDA0(r0);
    *(f32*)(p0 + 0x18) = r2;
    f32 r3 = func_00168CF0(p0);
    *(f32*)(p0 + 0x14) = r3;
    func_0016EF00(r0);
    f32 r5 = func_00168CF0(p0);
    *(f32*)(p0 + 0x1C) = r5;
}
/* CPlayerSpeedStatePluginInvincible_vfunc00 was func_003CE920 (address 0x003CE920); evidence: analysis/naming/names.csv */
