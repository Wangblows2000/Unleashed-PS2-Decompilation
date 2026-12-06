// CEnmThunderShield_Construct_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 204 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00865790[];
extern "C" u8 D_008657C0[];
extern "C" u8 D_00945180[];
extern "C" void func_0090DE90(void*, s32, s32, s32);
extern "C" void func_0090E0B0(void*, s32, s32, f32, f32, f32);
struct W15V00929180_1 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); };
extern "C" u8* CEnmThunderShield_Construct_ENM_DAY(u8* p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, f32 f0, f32 f1) {
    func_0090DE90(p0, p1, p2, p4);
    *(void**)(p0 + 0x1C) = D_00865790;
    *(void**)(p0 + 0x48) = D_008657C0;
    *(u8*)(p0 + 0x9D0) = 0;
    *(u32*)(p0 + 0x9D4) = 0;
    *(u32*)(p0 + 0x9D8) = 0;
    *(u32*)(p0 + 0x9DC) = 0;
    *(u32*)(p0 + 0x9E0) = -1;
    *(f32*)(p0 + 0x9E4) = f0;
    *(f32*)(p0 + 0x9E8) = f1;
    ((W15V00929180_1*)p0)->v37();
    func_0090E0B0(p0, p3, p5, 0.56f, 0.8f, 0.08f);
    *(u32*)p0 = *(u32*)D_00945180;
    return p0;
}
