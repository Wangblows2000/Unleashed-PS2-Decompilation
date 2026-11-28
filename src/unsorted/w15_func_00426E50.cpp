// func_00426E50 (SLUS_218.46, 200 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA0A0(void*);
extern "C" void func_001FA0B0(void*, void*);
extern "C" void func_00516E40(void*, void*);
extern "C" void func_001F9E80(void*, void*);
extern "C" void func_001F9F90(void*, f32);
extern "C" void func_00427000(void*, void*, void*, f32);
struct W15V00426E50_1 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(f32); };
struct W15V00426E50_2 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(f32); };
struct W15V00426E50_9 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(void*); };
extern "C" void func_00426E50(u8* p0, f32 f0) {
    u32 l40[16];
    u32 l30[4];
    func_001FA490((u8*)&l40, p0 + 0xC0);
    ((W15V00426E50_1*)p0)->v38(f0);
    ((W15V00426E50_2*)p0)->v39(f0);
    func_001FA0A0(p0 + 0xC0);
    func_001FA0B0(p0 + 0xC0, p0 + 0x210);
    func_00516E40((u8*)&l30, p0 + 0x184);
    func_001F9E80(p0 + 0xC0, (u8*)&l30);
    func_001F9F90(p0 + 0xC0, (0.017453292f * *(f32*)(p0 + 0x224)));
    func_00427000(p0, (u8*)&l40, p0 + 0xC0, *(f32*)(p0 + 0x228));
    ((W15V00426E50_9*)p0)->v29(p0 + 0xC0);
}
