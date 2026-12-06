// CSonicStatePluginSpinStarting_vfunc00 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00168CE0(void*);
extern "C" void func_00185C70(s32, f32);
extern "C" void func_001856E0(s32, s32);
extern "C" void CSonicStatePluginSpinStarting_vfunc00(u8* p0) {
    s32 r0 = func_00168CE0(p0);
    func_00185C70(r0, -1.0f);
    func_001856E0(r0, 0x58);
    func_001856E0(r0, 0x59);
    func_001856E0(r0, 0x5A);
    *(u8*)(p0 + 0x18) = 0;
    *(u8*)(p0 + 0x19) = 0;
    *(u32*)(p0 + 0x14) = 0;
    *(u8*)(p0 + 0x1A) = 0;
}
/* CSonicStatePluginSpinStarting_vfunc00 was func_00393620 (address 0x00393620); evidence: analysis/naming/names.csv */
