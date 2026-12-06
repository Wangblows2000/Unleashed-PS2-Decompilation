#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_008743B4;
extern u8 D_0098DA70[];
extern u8 D_0098DA58[];
extern void* D_00873260;
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
s32 func_002C5D30(s32, void*, s32, s32, f32);
void func_002C1A00(void*, s32, s32);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_008743B4) {
            func_002C2510(D_0098DA70);
            func_00539F80(D_0098DA70, (void*)func_002C2570, D_0098DA58);
            D_008743B4 = 1;
        }
        D_00873264 = (Mgr1*)D_0098DA70;
    }
    return D_00873264;
}
inline void Stop(s32 id) {
    Mgr1* m = GetMgr1();
    if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
}
struct CVector_RAYBIRD { f32 x, y, z; CVector_RAYBIRD(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_RAYBIRD() {} };
struct P { f32 x, y, z; P(const CVector_RAYBIRD& v) : x(v.x), y(v.y), z(v.z) {} };
struct M { u8 p[0xC0]; f32 fC0; };
struct S_B { u8 unk0[0x1c]; };
struct S : S_B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
    u8 p0[0xC8 - 0x20]; f32 fC8; u8 pq[0x4D0 - 0xCC]; u8 u4D0[0x594 - 0x4D0]; void* w594; u8 pz[0x9A0 - 0x598];
    s32 w9A0; u8 p2[0x9B0 - 0x9A4]; f32 f9B0; s32 w9B4; f32 f9B8; u8 p3[0x9C0 - 0x9BC];
    u8 u9C0[0x10]; u8 u9D0[0x10]; u8 p4[0xA40 - 0x9E0]; f32 fA40; u8 p5[0xAB8 - 0xA44]; f32 fAB8; u8 p6[0xAC4 - 0xABC]; M* wAC4;
    u8 p8[0xBD0 - 0xAC8]; u8 uBD0[0x10]; u8 p9[0xC90 - 0xBE0]; s32 wC90; s32 wC94; s32 wC98;
};
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001EC4E0(f32);
extern "C" CVector_RAYBIRD func_001F9D00(const void*);
extern "C" s64 func_00688688(f32);
extern "C" s32 func_00539600(s64, s64);
extern "C" s64 D_0086FFF0;
extern "C" void func_00989E10(S* s) {
    s->w9A0 = 0;
    func_00985180(s->u9C0, s->uBD0);
    func_00985180(s->u9D0, &CVector_RAYBIRD(0.0f, 0.0f, 5.5f));
    s->v26(0.2f, 0xB, 0, 0);
    s->w9B4 = 0;
    s->f9B8 = func_001EC4E0(s->fAB8 * func_0039C0D0(s->w594));
    s->f9B0 = 0.4f;
    s->wAC4->fC0 = 50.0f;
    s32 snd;
    if (func_00539600(func_00688688(s->fC8 / s->fA40), D_0086FFF0)) {
        snd = 0x20AE;
    } else {
        snd = 0x120AE;
    }
    if (s->wC98 != snd) {
        s32 id = s->wC90;
        if (id >= 0) {
            Stop(id);
            s->wC90 = -1;
        }
        if (snd != -1) {
            P p = func_001F9D00(s->u4D0);
            s->wC90 = func_002C5D30(snd, &p, 0, 0, 0.0f);
        }
        s->wC98 = snd;
    }
    func_002C1A00(D_00873260, 5, 3);
}
