#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
class UnkVirt_009162A0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
};
struct Mgr9162A0 { u8 b0; char pad[3]; void* w4; };
extern "C" {
extern Mgr9162A0* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_009488C0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* a, s32 b, s32 c, s32 d);
CVector_ENM_DAY func_001F9D00(const void* m);
s32 func_002C5D30(s32 id, const CVector_ENM_DAY& v, f32 f, s32 a, s32 b);
CVector_ENM_DAY func_008CF260(void* v, const CVector_ENM_DAY& r);
CVector_ENM_DAY func_008CF2B0(const void* v);
f32 func_005189C0(s32 a);
f32 func_00518920(s32 a);
void func_009102E0(void* p);
}
inline Mgr9162A0* GetMgr() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_009488C0);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr9162A0*)D_009481A0;
    }
    return D_00873264;
}
inline void PlaySe(u8* p, s32 se) {
    if (*(s32*)(p + 0xD28) != se) {
        s32 id = *(s32*)(p + 0xD24);
        if (id >= 0) {
            Mgr9162A0* m = GetMgr();
            if (m && m->b0 && m->w4) func_002C5000(m->w4, id, -1, -1);
        }
        *(s32*)(p + 0xD24) = func_002C5D30(se, func_001F9D00(p + 0x4D0), 0.0f, 0, 0);
        *(s32*)(p + 0xD28) = se;
    }
}
inline s32 ToIdx(f32 d) { return (s32)(182.044449f * d); }
extern "C" void func_009162A0(UnkVirt_009162A0* o) {
    u8* p = (u8*)o;
    switch (*(s16*)(p + 0x9A4)) {
    case 0:
        if (o->v28()) {
            PlaySe(p, 0xB2DAE);
            *(s32*)(p + 0xB98) = 0;
            func_008CF260(p + 0x9B0, *(CVector_ENM_DAY*)(p + 0xB10));
            *(u16*)(p + 0xA00) = 0x3C;
            *(u16*)(p + 0xA02) = 0x3C;
            (*(s16*)(p + 0x9A4))++;
        } else {
            *(f32*)(p + 0xB10) = *(f32*)(p + 0xB80);
            *(f32*)(p + 0xB14) = 1.0f;
            *(f32*)(p + 0x9B8) = *(f32*)(p + 0x9B8) - 0.1f;
            *(f32*)(p + 0xB18) = *(f32*)(p + 0x9B8);
        }
        break;
    default: {
        (*(u16*)(p + 0xA00))--;
        f32 s0 = func_005189C0(ToIdx(90.0f * (f32)(s32)(*(u16*)(p + 0xA02) - (*(u16*)(p + 0xA00) + 1)) / (f32)(u32)*(u16*)(p + 0xA02)));
        f32 c0 = func_00518920(ToIdx(90.0f * (f32)(s32)(*(u16*)(p + 0xA02) - (*(u16*)(p + 0xA00) + 1)) / (f32)(u32)*(u16*)(p + 0xA02)));
        f32 s1 = func_005189C0(ToIdx(90.0f * (f32)(s32)(*(u16*)(p + 0xA02) - *(u16*)(p + 0xA00)) / (f32)(u32)*(u16*)(p + 0xA02)));
        f32 c1 = func_00518920(ToIdx(90.0f * (f32)(s32)(*(u16*)(p + 0xA02) - *(u16*)(p + 0xA00)) / (f32)(u32)*(u16*)(p + 0xA02)));
        *(f32*)(p + 0xB14) = *(f32*)(p + 0xB14) + 120.0f * (s0 - s1);
        *(f32*)(p + 0xB18) = *(f32*)(p + 0xB18) + 240.0f * -(c1 - c0);
        if (*(u16*)(p + 0xA00) <= 0) {
            *(s32*)(p + 0xAA4) = 1;
            *(s32*)(p + 0xAA0) = 0;
            func_009102E0(p);
        }
        break;
    }
    }
    func_008CF260(p + 0xD00, func_008CF2B0(p + 0xB00));
    *(f32*)(p + 0xD10) = 3.0f;
}
