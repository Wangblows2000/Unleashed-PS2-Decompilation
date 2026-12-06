#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* m, void* p);
struct MD { char b[0x40]; MD(void* p) { func_001FA490(this, p); } };
class UnkVirt_0090DFD0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009836D0[];
extern u8 D_00978AC8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, MD* m, s32 b, s32 c);
s32 func_002AF860(void* m, s32 id);
u8* func_00164070(void* p);
f32* func_00164090(void* p);
void func_0090A1C0(void* o, s32 a);
s32 func_00909E80(void* o);
void func_00909EB0(void* o, s32 a, s32 b, s32 c, f32 k);
void func_0090A050(void* o, s32 a);
CVector_ENM_NIGH func_001F9D00(MD* m);
CVector_ENM_NIGH func_001F9C80(MD* m);
CVector_ENM_NIGH func_001F9CF0(MD* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
void func_002F37D0(void* p);
void func_00909450(void* o, void* p);
u8* func_002EE080();
void func_0059AC00(s32 h, f32 k);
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
extern "C" void EnmBigMother_CStateAttack_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    s32 st = *(s32*)(self + 0x5C);
    if (st == 10) {
        *(f32*)(self + 0x68) = *(f32*)(self + 0x68) + 0.016666668f * *func_00164090(self);
        if (*(f32*)(self + 0x68) > 1.2f) {
            func_0090A1C0(o, 0x43CAE);
            *(f32*)(self + 0x68) = 0.0f;
            *(s32*)(self + 0x5C) = 0;
        }
    } else if (st == 0) {
        if (func_00909E80(o)) {
            func_0090A1C0(o, 0xA3CAE);
            *(s32*)(o + 0xD9C) = 1;
            *(s32*)(o + 0xD98) = 1;
            func_00909EB0(o, 4, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 1;
        }
    } else if (st == 1) {
        if (func_00909E80(o)) {
            func_0090A050(o, 0);
            func_00909EB0(o, 5, 0, 0, 0.2f);
            *(s32*)(o + 0xD9C) = 0;
            *(s32*)(o + 0xD98) = 0;
            MD m(((UnkVirt_0090DFD0*)o)->v24());
            func_008D1D10(func_008D1D10(func_001F9D00(&m), func_008D29B0(func_001F9C80(&m), 5.0f)), func_008D29B0(func_001F9CF0(&m), 0.5f));
            *(s32*)(self + 0x60) = func_002AF780(GetMgr(), 0x33, &m, 0, 1);
            func_008D0250(o + 0xD50, func_001F9D00(&m));
            func_002F37D0(o + 0xC78);
            *(s32*)(o + 0xDA0) = 1;
            *(s32*)(self + 0x70) = 1;
            *(s32*)(self + 0x5C) = 2;
        }
    } else if (st == 2) {
        if (*(f32*)(self + 0x6C) > 10.0f) *(s32*)(o + 0xDA0) = 0;
        if (!func_002AF860(GetMgr(), *(s32*)(self + 0x60))) *(s32*)(self + 0x70) = 0;
        if (func_00909E80(o) && *(s32*)(self + 0x70) == 0) {
            func_00909450(o, D_00978AC8);
            return;
        }
    }
    if (*(s32*)(o + 0xDA0) == 1) {
        *(f32*)(self + 0x64) = *(f32*)(self + 0x64) + 0.016666668f * *func_00164090(self);
        *(f32*)(self + 0x6C) = *(f32*)(self + 0x6C) + *(f32*)(self + 0x64) * *(f32*)(func_002EE080() + 0xC);
        f32 t = *(f32*)(self + 0x6C) - 0.5f;
        *(f32*)(o + 0xD7C) = t;
        if (t < 0.0f) *(f32*)(o + 0xD7C) = 0.0f;
        func_0059AC00(*(s32*)(o + 0xBF8), *(f32*)(self + 0x6C));
    }
}
