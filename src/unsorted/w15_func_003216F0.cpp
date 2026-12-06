// func_003216F0 (SLUS_218.46, 176 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008719A8;
extern "C" u32 D_008719A4;
extern "C" u8* func_00164070(s32);
extern "C" void CPlayerSpeedStateWallJumpReady_Enter(s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E5D0(void*, void*, f32);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_0016E590(void*, void*);
struct W15V003216F0_10 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32); };
extern "C" void func_003216F0(s32 p0) {
    u32 l40[4];
    u32 l30[4];
    u8* r0 = func_00164070(p0);
    CPlayerSpeedStateWallJumpReady_Enter(p0);
    func_000DCC90((u8*)&l40, D_008719A8);
    func_0016E5D0(r0, (u8*)&l40, 0.0f);
    func_000D2760((u8*)&l40, -1);
    func_001856D0(r0, 0x3E);
    func_000DCC90((u8*)&l30, D_008719A4);
    func_0016E590(r0, (u8*)&l30);
    func_000D2760((u8*)&l30, -1);
    func_001856D0(r0, 0x15);
    ((W15V003216F0_10*)r0)->v36(5);
}
