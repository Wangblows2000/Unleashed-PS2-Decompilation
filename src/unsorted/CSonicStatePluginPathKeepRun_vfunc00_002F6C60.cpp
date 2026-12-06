// CSonicStatePluginPathKeepRun_vfunc00 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008718A4;
extern "C" s32 func_00168CE0(s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E5C0(s32, void*, f32);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_001856D0(s32, s32);
extern "C" s32 func_00185AB0(s32, f32);
extern "C" s32 CSonicStatePluginPathKeepRun_vfunc00(s32 p0) {
    u32 l20[4];
    s32 r0 = func_00168CE0(p0);
    func_000DCC90((u8*)&l20, D_008718A4);
    func_0016E5C0(r0, (u8*)&l20, 0.0f);
    func_000D2760((u8*)&l20, -1);
    func_001856D0(r0, 7);
    func_001856D0(r0, 0x43);
    func_001856D0(r0, 0x3C);
    s32 r7 = func_00185AB0(r0, -1.0f);
    return r7;
}
/* CSonicStatePluginPathKeepRun_vfunc00 was func_002F6C60 (address 0x002F6C60); evidence: analysis/naming/names.csv */
