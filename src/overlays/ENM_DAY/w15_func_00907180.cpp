// func_00907180 (PS2ROOT/BIN/ENM_DAY.BIN, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_009073D0(void*);
extern "C" void func_00907450(void*);
extern "C" void func_0029BBE0(void*, s32);
extern "C" void func_008F1F80(void*, s32, s32);
extern "C" s32 func_008F0D90(void*, f32);
struct W15V00907180_0 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); };
struct W15V00907180_1 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); };
extern "C" s32 func_00907180(u8* p0, f32 f0) {
    ((W15V00907180_0*)p0)->v40();
    ((W15V00907180_1*)p0)->v41();
    *(void**)(p0 + 0x594) = p0 + 0x5A0;
    *(void**)(p0 + 0x598) = p0 + 0x5A0;
    func_009073D0(p0);
    func_00907450(p0);
    func_0029BBE0(p0 + 0xA4C, 1);
    func_008F1F80(p0, 2, 2);
    s32 r6 = func_008F0D90(p0, f0);
    return r6;
}
