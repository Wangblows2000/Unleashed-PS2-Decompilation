#include "common.h"
class UnkVirt_001B8880 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(f32 a, s32 b); };
extern "C" UnkVirt_001B8880* func_00164070(void);
extern "C" void func_000DCC90(void* a, s32 b);
extern "C" void func_0016E5A0(void* a, void* b);
extern "C" void func_000D2760(void* a, s32 b);
extern "C" void func_0016EA50(void* a, void* b);
extern "C" void func_001871F0(void* a);
extern "C" void func_001E25D0(void* a);
extern "C" void func_002D6320(void* a, s32 b);
extern "C" void func_001856E0(void* a, s32 b);
extern "C" s32 func_00191D50(void* a, s32 b);
extern "C" void func_00191D70(void* a);
extern "C" void func_00185C20(void* a);
extern s32 D_00870F64;
extern f32 D_00870190;
extern u8 D_007C2DE0[];
extern "C" void func_001B8880(void) {
    UnkVirt_001B8880* o = func_00164070();
    char tmp[16];
    func_000DCC90(tmp, D_00870F64);
    func_0016E5A0(o, tmp);
    func_000D2760(tmp, -1);
    func_0016EA50(o, D_007C2DE0);
    func_001871F0(o);
    func_001E25D0(o);
    o->v37(D_00870190, 10);
    func_002D6320((u8*)o + 0x3FC, 4);
    func_001856E0(o, 0x51);
    if (func_00191D50(o, 0x11)) func_00191D70(o);
    func_00185C20(o);
}
