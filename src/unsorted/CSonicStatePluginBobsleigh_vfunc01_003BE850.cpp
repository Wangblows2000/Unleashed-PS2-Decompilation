// CSonicStatePluginBobsleigh_vfunc01 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00871D38;
extern "C" u32 D_008731D0;
extern "C" s32 func_00168CE0(s32);
extern "C" void func_001DC4E0(s32, s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E5A0(s32, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_00188E80(s32, s32);
extern "C" s32 CSonicStatePluginBobsleigh_vfunc01(s32 p0) {
    u32 l20[4];
    s32 r0 = func_00168CE0(p0);
    func_001DC4E0(r0, 0);
    func_000DCC90((u8*)&l20, D_00871D38);
    func_0016E5A0(r0, (u8*)&l20);
    func_000D2760((u8*)&l20, -1);
    s32 r5 = func_00188E80(r0, D_008731D0);
    return r5;
}
/* CSonicStatePluginBobsleigh_vfunc01 was func_003BE850 (address 0x003BE850); evidence: analysis/naming/names.csv */
