#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_008743B8;
extern u8 D_0098DC90[];
extern u8 D_0098DC80[];
void func_002AF3C0(void* obj);
void func_002AF400(void* obj, s32 flags);
s32 func_002AF780(void* mgr, s32 id, s32 m, s32 a, s32 b);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002C5D30(s32, void*, s32, s32, f32);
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
struct CVector_RAYBIRD { f32 x, y, z; virtual ~CVector_RAYBIRD() {} };
struct P { f32 x, y, z; P(const CVector_RAYBIRD& v) : x(v.x), y(v.y), z(v.z) {} };
struct M { u8 p[0x70]; f32 f70; };
struct S_B { u8 unk0[0x1c]; };
struct S : S_B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
    u8 p0[0x4D0 - 0x20]; u8 u4D0[0x594 - 0x4D0]; void* w594; u8 pz[0x9A0 - 0x598];
    s32 w9A0; u8 p2[0x9B0 - 0x9A4]; f32 f9B0; f32 f9B4; f32 f9B8; u8 p3[0x9C0 - 0x9BC];
    u8 u9C0[0x10]; u8 u9D0[0x10]; u8 p5[0xAB8 - 0x9E0]; f32 fAB8; u8 p6[0xAC0 - 0xABC]; s32 wAC0; M* wAC4;
    u8 p8[0xBD0 - 0xAC8]; f32 fBD0; u8 p9[0xC08 - 0xBD4]; s32 wC08;
};
extern "C" f32 fabsf(f32);
extern "C" void func_00447460(M*, f32);
extern "C" s32 func_00278A50(S*);
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861C0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861D0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009860F0(const void*, f32);
extern "C" CVector_RAYBIRD func_00989490(const void*, f32);
extern "C" CVector_RAYBIRD func_001F9D00(const void*);
extern "C" s32 func_00680488();
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001EC4E0(f32);
extern "C" void func_0098AA40(S*, s32);
inline s32 RandSe() {
    s32 id = -1;
    switch (func_00680488() % 3) {
    case 0: id = 0x720AE; break;
    case 1: id = 0x820AE; break;
    case 2: id = 0x920AE; break;
    }
    return id;
}
extern "C" void func_00989900(S* s) {
    if (s->wAC4->f70 > -8.0f) s->f9B0 = s->f9B0 + 0.01f;
    if (s->f9B0 > 0.0f) func_00447460(s->wAC4, s->f9B0);
    if (func_00278A50(s)) {
        s->f9B0 = s->f9B0 - 0.005f * s->fAB8;
    } else {
        s->f9B0 = s->f9B0 - 0.0025f * s->fAB8;
    }
    switch (s->w9A0) {
    case 0:
        if (s->f9B4 < s->f9B8) {
            func_00985180(&s->fBD0, &func_009861D0(&func_00989490(&func_009860F0(&func_009861C0(s->u9D0, s->u9C0), s->f9B4), s->f9B8), s->u9C0));
        } else {
            if (!func_00278A50(s)) {
                s->wC08 = func_002AF780(GetMgr2(), 0xE1, 0, 0, 0);
                s->wAC0 = 1;
                P p = func_001F9D00(s->u4D0);
                func_002C5D30(0xA20AE, &p, 0, 0, 0.0f);
            }
            s32 id = RandSe();
            P p2 = func_001F9D00(s->u4D0);
            func_002C5D30(id, &p2, 0, 0, 0.0f);
            s->v26(0.2f, 1, 0, 0);
            s->f9B4 = 0.0f;
            s->f9B8 = func_001EC4E0(s->fAB8 * func_0039C0D0(s->w594));
            s->w9A0++;
        }
        break;
    case 1:
    case 2:
        if (s->f9B4 < s->f9B8) {
            if (fabsf(s->fBD0 > 0.1f)) {
                if (s->fBD0 > 0.0f) {
                    s->fBD0 -= 0.1f;
                } else {
                    s->fBD0 += 0.1f;
                }
            } else {
                s->fBD0 = 0.0f;
            }
        } else {
            if (s->w9A0 == 1) {
                s32 id = RandSe();
                P p3 = func_001F9D00(s->u4D0);
                func_002C5D30(id, &p3, 0, 0, 0.0f);
                if (func_00278A50(s)) {
                    s->v26(0.2f, 2, 0, 0);
                } else {
                    func_0098AA40(s, 7);
                    return;
                }
            } else if (s->w9A0 == 2) {
                func_0098AA40(s, 6);
                return;
            }
            s->f9B4 = 0.0f;
            s->f9B8 = func_001EC4E0(s->fAB8 * func_0039C0D0(s->w594));
            s->w9A0++;
        }
        break;
    }
    s->f9B4 += func_001EC4E0(s->fAB8);
}
