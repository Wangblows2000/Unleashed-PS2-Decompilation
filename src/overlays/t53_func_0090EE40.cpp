#include "common.h"
extern "C" void func_001F9760(void* out, const void* in);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const void* in) { func_001F9760(this, in); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& in) { func_001F9760(this, &in); }
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 { f32 m[16]; };
class UnkVirt_0090EE40 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual M40* v24();
};
extern CVector_ENM_NIGH D_007C2DD0;
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009836D0[];
extern u8 D_00978AC8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
u8* func_00164070(void* p);
s32 func_002F9570();
void func_00909450(void* o, void* p);
void func_001FA490(M40* d, M40* s);
void func_001FA090(M40* m, f32 x, f32 y, f32 z);
s32 func_00405D70(s32 h);
void func_0090A1C0(void* o, s32 a);
CVector_ENM_NIGH func_009098F0(void* o);
s32 func_009098A0(void* o, const CVector_ENM_NIGH& v, f32 k);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void Vec3_Normalize(CVector_ENM_NIGH* v);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
u8* func_002EE080();
void func_00909710(void* o, CVector_ENM_NIGH* v, s32 a, f32 k);
CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& a);
f32 func_001F96E0(const CVector_ENM_NIGH* a, const CVector_ENM_NIGH* b);
s32 func_00909790(void* o, CVector_ENM_NIGH* v);
s32 func_009097D0(void* o, s32 a, s32 b, s32 c);
void func_00909820(void* o);
void func_00909EB0(void* o, s32 a, s32 b, s32 c, f32 k);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009836D0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmBigMother_CStateEvilDie_vfunc05_ENM_NIGH(u8* self) {
    s32 h;
    u8* o = func_00164070(self);
    if (!func_002F9570()) {
        func_00909450(o, D_00978AC8);
        return;
    }
    f32 t;
    s32 v;
    t = *(volatile f32*)(*(u8**)(o + 0x594) + 0x110) / 30.0f;
    v = *(s32*)(*(u8**)(o + 0x594) + 0x128);
    if (*(s32*)(self + 0x64) != v) {
        *(s32*)(self + 0x64) = v;
        *(s32*)(self + 0x60) = 0;
    }
    f32 tbl[2] = { 1.3f, 2.5f };
    if (*(s32*)(self + 0x60) != 2 && t >= tbl[*(s32*)(self + 0x60)]) {
        M40 m;
        func_001FA490(&m, ((UnkVirt_0090EE40*)o)->v24());
        func_001FA090(&m, 2.0f, 2.0f, 2.0f);
        h = *(s32*)(o + 0xCC4);
        func_002AF780(GetMgr(), func_00405D70(h), &m, 0, 1);
        func_0090A1C0(o, 0x3CAE);
        *(s32*)(self + 0x60) += 1;
    }
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        if (func_009098A0(o, func_009098F0(o), 8.0f)) {
            func_008D0250(o + 0xD00, D_007C2DD0);
            *(s32*)(self + 0x5C) = 1;
        } else {
            CVector_ENM_NIGH d = func_008D2A00(*(CVector_ENM_NIGH*)(o + 0x520), func_009098F0(o));
            Vec3_Normalize(&d);
            func_001F94D0(&d, 10.0f);
            h = (s32)*(f32*)(func_002EE080() + 0x14);
            func_00909710(o, &d, h, *(f32*)(func_002EE080() + 0x10));
        }
    } else if (st == 1) {
        CVector_ENM_NIGH p(o + 0xCF0);
        CVector_ENM_NIGH d = func_008D2A00(func_009098F0(o), *(CVector_ENM_NIGH*)(o + 0x520));
        d.y = 0.0f;
        p.y = 0.0f;
        func_008D0250(&d, func_001F93C0(d));
        if (func_001F96E0(&p, &d) < 0.7f) {
            CVector_ENM_NIGH w(d);
            h = func_00909790(o, &w);
            *(s32*)(o + 0xD80) += func_009097D0(o, *(s32*)(o + 0xD80), h, (s32)*(f32*)(func_002EE080() + 0x14));
            func_00909820(o);
            f32 k = *(f32*)(func_002EE080() + 0x10);
            *(f32*)(o + 0xD00) = *(f32*)(o + 0xCF0) * k;
            *(f32*)(o + 0xD08) = *(f32*)(o + 0xCF8) * k;
        } else {
            func_00909EB0(o, 0xB, 1, 0, 0.2f);
            *(f32*)(o + 0xD00) = *(f32*)(o + 0xD00) * 0.9f;
            *(f32*)(o + 0xD08) = *(f32*)(o + 0xD08) * 0.9f;
        }
    }
}
