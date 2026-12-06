#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct Unk3AE0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(s32);  char pad[0x110]; void* p114; };
extern "C" Unk3AE0* func_00164070(void*);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E590(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_001DC4E0(void*, s32);
extern "C" void func_00176D50(void*);
extern "C" CVector func_00183720(void*);
extern "C" s32 func_00167510(void*, void*, void*, s32);
extern "C" f32 func_00167660(void*);
extern "C" CVector func_0016F6D0(f32, CVector*);
extern "C" void func_00183560(void*, void*);
extern "C" void func_00188DC0(void*, s32);
extern s32 D_00870EF0;
extern s32 D_008731C8;
extern f32 D_00872EAC;
extern "C" void CSonicContext_CStateSliding_Enter(void* a) {
    Unk3AE0* s0 = func_00164070(a);
    void* q; f32 w;
    char tmpb[24];
    func_0016E2C0(s0, 0x68);
    func_000DCC90(tmpb + 8, D_00870EF0);
    func_0016E590(s0, tmpb + 8);
    func_000D2760(tmpb + 8, -1);
    func_001DC4E0(s0, 1);
    func_00176D50(a);
    f32 f;
    {
    CVector v = func_00183720(s0);
    if (func_00167510(s0->p114, &q, &w, 0xA1)) f = w * func_00167660(q);
    else f = D_00872EAC;
    CVector r = func_0016F6D0(f, &v);
    func_00183560(s0, &r);
    }
    s0->v41(4);
    s0->v36(0x1E);
    func_00188DC0(s0, D_008731C8);
}
/* CSonicContext_CStateSliding_Enter was func_001B3AE0 (address 0x001B3AE0); evidence: analysis/naming/names.csv */
