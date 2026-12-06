#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct Unk96D0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(void*);  char pad[0x400]; };
struct Obj { char pad[0x70]; s32 f70, f74, f78, f7c, f80; char pad2[0x1C]; char a0[0x10]; u8 b0; };
extern "C" Unk96D0* func_00164070(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_00185AB0(void*, f32);
extern "C" CVector func_00184270(void*);
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_001832D0(void*, const char*);
extern "C" void func_001871A0(void*, f32);
extern "C" void func_001859B0(void*, void*);
extern "C" void func_00183660(void*);
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_000D2760(void*, s32);
extern char D_007C2DD0[];
extern char D_007B7970[];
extern "C" void CSonicStateSelectJump_Enter(Obj* a) {
    Unk96D0* s0 = func_00164070(a);
    if (func_001856C0(s0, 0x20) == 0) {
        func_0016E2C0(s0, 0x83);
        a->b0 = func_001856C0(s0, 0x14);
        func_00185AB0(s0, -1.0f);
        func_000DB420(a->a0, &func_00184270(s0));
        func_001832D0(s0, D_007C2DD0);
        func_001871A0(s0, -1.0f);
        func_001859B0(s0, a->a0);
        func_00183660(s0);
        char t[16];
        func_000DCC90(t, D_007B7970);
        s0->v35(t);
        func_000D2760(t, -1);
        a->f70 = 0;
        a->f74 = 2;
        a->f78 = 0;
        a->f7c = 0;
        a->f80 = 0;
    }
}
/* CSonicStateSelectJump_Enter was func_001B96D0 (address 0x001B96D0); evidence: analysis/naming/names.csv */
