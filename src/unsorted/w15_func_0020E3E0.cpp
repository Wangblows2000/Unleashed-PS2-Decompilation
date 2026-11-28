// func_0020E3E0 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00164070(s32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_001DC4E0(void*, s32);
extern "C" void func_002D62C0(void*, s32);
extern "C" s32 func_00176D50(s32);
struct W15V0020E3E0_4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32); };
extern "C" s32 func_0020E3E0(s32 p0) {
    u8* r0 = func_00164070(p0);
    func_0016E2C0(r0, 0x7A);
    func_001DC4E0(r0, 1);
    func_002D62C0(r0 + 0x3FC, 8);
    ((W15V0020E3E0_4*)r0)->v36(8);
    s32 r5 = func_00176D50(p0);
    return r5;
}
