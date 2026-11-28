// func_0020E6C0 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C4F20[];
extern "C" u8* func_00164070(s32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_000DCC90(void*, void*);
extern "C" s32 func_000D2760(void*, s32);
struct W15V0020E6C0_3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(void*); };
extern "C" s32 func_0020E6C0(s32 p0) {
    u32 l20[4];
    u8* r0 = func_00164070(p0);
    func_0016E2C0(r0, 0x82);
    func_000DCC90((u8*)&l20, D_007C4F20);
    ((W15V0020E6C0_3*)r0)->v35((u8*)&l20);
    s32 r4 = func_000D2760((u8*)&l20, -1);
    return r4;
}
