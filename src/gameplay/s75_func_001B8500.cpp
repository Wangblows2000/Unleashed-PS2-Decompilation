#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct W { f32 x, y, z, w; char pad[0x30]; };
struct Unk8500 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();  char pad[0x400]; };
struct Obj { s32 pad[0x1A]; s32 f68; };
extern "C" Unk8500* func_00164070(void*);
extern "C" void func_002D62C0(void*, s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E580(void*, void*);
extern "C" void func_0016E590(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_001871A0(void*, f32);
extern "C" void func_001FA410(W*, const C_0084A2C0&);
extern "C" void func_001F9F00(W*, f32);
extern "C" void func_0016EA50(void*, W*);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_001E4EA0(void*, s32);
extern "C" s32 func_001E2400(void*);
extern "C" void func_001E25C0(void*, s32);
extern "C" void func_00185AB0(void*, f32);
extern s32 D_00870F60;
extern s32 D_00870F64;
extern f32 D_0087010C;
extern "C" void func_001B8500(Obj* a) {
    Unk8500* s0 = func_00164070(a);
    func_002D62C0((char*)s0 + 0x3FC, 4);
    {
        char t[16];
        func_000DCC90(t, D_00870F60);
        func_0016E580(s0, t);
        func_000D2760(t, -1);
    }
    s0->v48();
    func_0016E2C0(s0, 0xA5);
    {
        char t[16];
        func_000DCC90(t, D_00870F64);
        func_0016E590(s0, t);
        func_000D2760(t, -1);
    }
    func_001871A0(s0, -1.0f);
    a->f68 = 0;
    W w;
    func_001FA410(&w, C_0084A2C0(0.0f, 0.0f, -0.5f));
    func_001F9F00(&w, D_0087010C);
    func_0016EA50(s0, &w);
    s0->v36(10);
    func_001856D0(s0, 0x51);
    func_001E4EA0(s0, 3);
    func_001E25C0(s0, func_001E2400(s0));
    func_00185AB0(s0, -1.0f);
}
