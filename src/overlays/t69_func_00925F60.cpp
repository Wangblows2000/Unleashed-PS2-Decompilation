#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct V3_925F60 {
    f32 x, y, z;
    V3_925F60(const CVector_ENM_DAY& c) : x(c.x), y(c.y), z(c.z) {}
};
struct M925F60 { f32 m[16]; };
struct P925F60 { u8 pad0[0x110]; f32 unk110; };
class O925F60 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
    u8 pad20[0x4D0 - 0x20];
    u8 unk4D0[0x50];
    CVector_ENM_DAY unk520;
    u8 pad530[0x594 - 0x530];
    P925F60* unk594;
    u8 pad598[0x9A8 - 0x598];
    s32 unk9A8;
    u8 pad9AC[4];
    CVector_ENM_DAY unk9B0;
    CVector_ENM_DAY unk9C0;
    u8 pad9D0[0xA24 - 0x9D0];
    s32 unkA24;
    s32 unkA28;
    u8 padA2C[0xC94 - 0xA2C];
    s32 unkC94;
    u8 padC98[0xCC0 - 0xC98];
    CVector_ENM_DAY unkCC0;
    CVector_ENM_DAY unkCD0;
    u8 padCE0[0x1730 - 0xCE0];
    u8 unk1730[4];
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948A10[];
extern f32 D_00944A10[];
extern void* const D_0093C050[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF780(void* mgr, s32 a, M925F60* m, s32 b, s32 c);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& a, f32 f);
CVector_ENM_DAY func_008E4F30(const CVector_ENM_DAY& a, f32 f);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_00920F40(O925F60* s);
void func_0091FE20(O925F60* s, CVector_ENM_DAY v, f32 f);
CVector_ENM_DAY func_001F9D00(const void* m);
s32 func_002C5D30(s32 id, const V3_925F60& v, f32 f, s32 a, s32 b);
void func_0039CCF0(void* a, void* b, M925F60* m, void* c);
void func_001FA090(M925F60* m, f32 x, f32 y, f32 z);
void func_00922790(O925F60* s);
s32 func_009270E0(void* p);
f32 SetObjectCharacter_vfunc01(O925F60* s);
void func_00921A40(O925F60* s, f32 f);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948A10);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
inline void PlaySe(O925F60* s, s32 id) {
    V3_925F60 w = func_001F9D00(s->unk4D0);
    func_002C5D30(id, w, 0.0f, 0, 0);
}
inline void Push(O925F60* s) {
    CVector_ENM_DAY d = func_008D0AE0(func_00920F40(s), s->unk520);
    func_0091FE20(s, d, 4.0f);
}
extern "C" void func_00925F60(O925F60* s) {
    s32 n = --s->unkA24;
    if (n >= 0) {
        s32 m = s->unkA28;
        u32 a = (u16)(((m + 1) * m) / 2);
        func_008CF260(&s->unkCC0, func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(s->unk9C0, s->unk9B0), (f32)(u32)(u16)((u16)a - ((n - 1) * n) / 2)), (f32)(u32)a), s->unk9B0));
        Push(s);
        f32 v = s->unk594->unk110;
        if (s->unk9A8 < 7 && v >= D_00944A10[s->unk9A8]) {
            if (++s->unk9A8 == 7) {
                PlaySe(s, 0x832AE);
            } else {
                PlaySe(s, 0x732AE);
            }
        }
    } else {
        s->unkC94 = 1;
        func_008CF260(&s->unkCC0, s->unkCD0);
    }
    if (s->v28()) {
        M925F60 mt;
        func_0039CCF0(s->unk594, D_0093C050[0], &mt, s->unk4D0);
        func_001FA090(&mt, 2.0f, 2.0f, 2.0f);
        func_002AF780(GetMgr(), 0x75, &mt, 0, 1);
        PlaySe(s, 0x432AE);
        func_00922790(s);
        if (!func_009270E0(s->unk1730)) {
            func_00921A40(s, 60.0f * SetObjectCharacter_vfunc01(s));
        }
    }
}
