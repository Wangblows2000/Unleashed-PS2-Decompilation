#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct Unk9DB0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(void*); virtual void v36(s32);  char pad[0x110]; void* p114; };
struct Unk164 { char pad[0x114]; void* p114; };
extern "C" Unk9DB0* func_00164070();
extern "C" s32 func_00167510(void*, void*, void*, s32);
extern "C" f32 func_00167660(void*);
extern "C" void func_0018A7E0(void*, f32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_00185AB0(void*, f32);
extern "C" void func_00183380(void*, void*);
extern "C" void func_00188DC0(void*, s32);
extern "C" void func_001856D0(void*, s32);
extern char D_007B7A00[];
extern f32 D_00872EE4;
extern s32 D_008731D4;
extern "C" void CSonicStateStomping_Enter() {
    Unk9DB0* s0 = func_00164070();
    void* q; f32 w; f32 t;
    if (func_00167510(s0->p114, &q, &w, 0x10A)) t = w * func_00167660(q);
    else t = D_00872EE4;
    func_0018A7E0(s0, t);
    func_0016E2C0(s0, 0xA2);
    {
        char str[16];
        func_000DCC90(str, D_007B7A00);
        s0->v35(str);
        func_000D2760(str, -1);
    }
    func_00185AB0(s0, -1.0f);
    {
        void* q2; f32 w2; f32 t2;
        if (func_00167510(s0->p114, &q2, &w2, 0xDF)) t2 = w2 * func_00167660(q2);
        else t2 = D_00872EE4;
        CVector c(0.0f, -t2, 0.0f);
        func_00183380(s0, &c);
    }
    func_00188DC0(s0, D_008731D4);
    s0->v36(0xB);
    s0->v36(0x1E);
    func_001856D0(s0, 0x1C);
}
/* CSonicStateStomping_Enter was func_001B9DB0 (address 0x001B9DB0); evidence: analysis/naming/names.csv */
