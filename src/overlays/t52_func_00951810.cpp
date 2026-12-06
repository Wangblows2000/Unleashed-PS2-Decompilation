#include "common.h"
class UnkVirt_00951810 {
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
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Mtx { char b[0x40]; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839A0[];
extern u8 D_007C2DD0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
s32 func_002AF780(void* mgr, s32 a, Mtx* m, s32 b, s32 c);
u8* func_00164070(void* p);
CVector_ENM_NIGH func_008D0250(void* a, const void* b);
Mtx func_00922840(u8* o);
CVector_ENM_NIGH func_001F9C80(const Mtx& m);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const void* b);
CVector_ENM_NIGH func_001F93C0(const void* v);
void func_001FA490(Mtx* d, void* s);
CVector_ENM_NIGH func_001F9D00(const Mtx* m);
CVector_ENM_NIGH func_001F9CF0(const Mtx* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(Mtx* d, const CVector_ENM_NIGH& v);
void func_0092C160(u8* o, s32 a, s32 b, s32 c, s32 d, f32 k);
s32 func_00922D30(u8* o, s32 a, s32 b, s32 c);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839A0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmFireMaster_CStateFireCharge_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    if (*(s32*)(o + 0x1060) == 2) *(s32*)(o + 0x1060) = 0;
    s32 m = *(s32*)(o + 0x1060);
    if (m == 0) {
        func_008D0250(o + 0xCD0, D_007C2DD0);
        if (func_002AF860(GetMgr(), *(s32*)(o + 0x10A4))) {
            func_002AFBD0(GetMgr(), *(s32*)(o + 0x10A4));
        }
        f32 dot = func_001F96E0(func_001F9C80(func_00922840(o)), o + 0xCB0);
        CVector_ENM_NIGH n = func_001F93C0(o + 0xCB0);
        if (dot > 0.0f) {
            *(f32*)(o + 0xCD0) = 5.0f * n.x;
            *(f32*)(o + 0xCD8) = 5.0f * n.z;
        } else {
            *(f32*)(o + 0xCD0) = 5.0f * -n.x;
            *(f32*)(o + 0xCD8) = 5.0f * -n.z;
        }
        Mtx b;
        func_001FA490(&b, ((UnkVirt_00951810*)o)->v24());
        func_001F9D70(&b, func_008D1D10(func_001F9D00(&b), func_008D29B0(func_001F9CF0(&b), 2.0f)));
        *(s32*)(self + 0x64) = func_002AF780(GetMgr(), 0x28, &b, 0, 1);
        *(s32*)(o + 0xD80) = 0;
        func_0092C160(o, 0x21, 1, 0, 0, 1.0f);
        *(s32*)(self + 0x68) = -1;
        *(s32*)(self + 0x68) = func_00922D30(o, 0xC1CAE, 0, -1);
        *(s32*)(self + 0x60) = 100;
    } else if (m == 1) {
        func_008D0250(o + 0xCD0, D_007C2DD0);
        if (*(s32*)(o + 0x10C0) == 0) {
            *(s32*)(self + 0x60) = 0x65;
        } else {
            *(s32*)(self + 0x60) = 0;
        }
    }
    *(s32*)(o + 0xDA4) = 1;
}
