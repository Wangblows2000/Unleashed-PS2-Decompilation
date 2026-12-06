#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_008743B4;
extern u8 D_0098DA70[];
extern u8 D_0098DA58[];
extern void* D_00873234;
extern s8 D_008743B8;
extern u8 D_0098DC90[];
extern u8 D_0098DC80[];
extern void* D_00873260;
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_002AF3C0(void* obj);
void func_002AF400(void* obj, s32 flags);
s32 func_002AF780(void* mgr, s32 id, s32 m, s32 a, s32 b);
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
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_008743B8) {
            func_002AF3C0(D_0098DC90);
            func_00539F80(D_0098DC90, (void*)func_002AF400, D_0098DC80);
            D_008743B8 = 1;
        }
        D_00873234 = D_0098DC90;
    }
    return D_00873234;
}
inline void Stop(s32 id) {
    Mgr1* m = GetMgr1();
    if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
}
struct CVector_RAYBIRD { f32 x, y, z; CVector_RAYBIRD(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_RAYBIRD() {} };
struct P { f32 x, y, z; P(const CVector_RAYBIRD& v) : x(v.x), y(v.y), z(v.z) {} };
struct M { u8 p[0xB8]; s32 wB8; };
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
    u8 u9C0[0x10]; u8 u9D0[0x10]; u8 p4[0xAB4 - 0x9E0]; s32 wAB4; f32 fAB8; u8 p6[0xAC4 - 0xABC]; M* wAC4;
    u8 p7[0xB04 - 0xAC8]; s32 wB04; u8 p7b[0xB10 - 0xB08]; u8 uB10[0xB3C - 0xB10]; s32 wB3C; u8 p7c[0xBA4 - 0xB40]; s32 wBA4;
    u8 p8[0xBD0 - 0xBA8]; f32 fBD0; u8 p8b[0xC10 - 0xBD4]; s32 wC10; u8 p9[0xC60 - 0xC14]; s32 wC60[3]; s32 wC6C;
    u8 pa[0xC90 - 0xC70]; s32 wC90; s32 wC94; s32 wC98; s32 wC9C;
};
struct G2 { u8 p[0xD0]; };
extern "C" G2* D_00872F48;
extern "C" void func_00447FE0(void*, s32, s32, f32);
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001EC4E0(f32);
extern "C" s32 func_00278A50(S*);
extern "C" void func_00986AD0(S*, f32);
extern "C" void func_004905A0(void*);
extern "C" s32 func_00680488();
extern "C" CVector_RAYBIRD func_001F9D00(const void*);
extern "C" void func_001ECC90(void*, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_009894B0(S* s) {
    func_00447FE0(s->wAC4, 0, 0, 0.0f);
    s->wAC4->wB8 = 0;
    s->w9A0 = 0;
    func_00985180(s->u9C0, &s->fBD0);
    func_00985180(s->u9D0, &CVector_RAYBIRD(s->fBD0 / 3.0f, 0.0f, 5.5f));
    s->f9B0 = 0.6f;
    s->v26(0.2f, 0, 0, 0);
    s->w9B4 = 0;
    s->f9B8 = func_001EC4E0(s->fAB8 * func_0039C0D0(s->w594));
    func_00986AD0(s, func_00278A50(s) ? 25.0f : 100.0f);
    if (s->wC98 != -1) {
        s32 id = s->wC90;
        if (id >= 0) {
            Stop(id);
            s->wC90 = -1;
        }
        s->wC98 = -1;
    }
    func_004905A0(s->uB10);
    func_002C1A00(D_00873260, 5, (func_00278A50(s) && func_00680488() % 2 == 0) ? 6 : 2);
    s32 cnt;
    f32 h = s->fC8;
    cnt = 0;
    if (h <= 10.0f) cnt = 3;
    else if (h <= 30.0f) cnt = 2;
    else if (h <= 50.0f) cnt = 1;
    if (cnt > 3) cnt = 3;
    for (s32 i = 0; i < cnt; i++) {
        if (s->wC60[i] < 0) s->wC60[i] = func_002AF780(GetMgr2(), 0xE2, 0, 0, 0);
    }
    if (cnt > 0) {
        if (s->wC94 < 0) {
            P p = func_001F9D00(s->u4D0);
            s->wC94 = func_002C5D30(0x220AE, &p, 0, 0, 0.0f);
        }
    }
    s32 lvl, f;
    if (s->fC8 > 60.0f) {
        lvl = 0; f = 0;
    } else if (s->fC8 > 30.0f) {
        lvl = 1; f = 0;
    } else {
        lvl = 2; f = 0;
    }
    s->wB04 = lvl;
    s->wB3C = f;
    s->wC9C = lvl;
    if (!func_00278A50(s)) func_001ECC90(D_00872F48, 0);
    s->wAB4 = 0;
    s->wBA4 = 0;
    if (s->wC10 != 0) {
        func_002C5C30(0x1720A9, 0, 0, 0);
        s->wC10 = 0;
    }
    s->wC6C = 0;
}
