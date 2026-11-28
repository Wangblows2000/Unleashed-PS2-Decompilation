// func_00206810 (SLUS_218.46, 136 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00871290;
extern "C" u8* func_00164070(s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E590(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_001FA3D0(void*, f32, f32, f32);
extern "C" void func_0016EA50(void*, void*);
extern "C" void func_001856D0(void*, s32);
struct W15V00206810_7 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); };
extern "C" void func_00206810(s32 p0) {
    u32 l60[4];
    u32 l20[16];
    u8* r0 = func_00164070(p0);
    func_000DCC90((u8*)&l60, D_00871290);
    func_0016E590(r0, (u8*)&l60);
    func_000D2760((u8*)&l60, -1);
    func_001FA3D0((u8*)&l20, 1.0f, 0.1f, 1.0f);
    func_0016EA50(r0, (u8*)&l20);
    func_001856D0(r0, 0x13);
    ((W15V00206810_7*)r0)->v25();
}
