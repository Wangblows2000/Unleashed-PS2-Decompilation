#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 { char b[0x40]; };
extern "C" void func_001FA490(void* m, void* p);
struct MD { char b[0x40]; MD(void* p) { func_001FA490(this, p); } };
class UnkVirt_009631A0 {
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
extern CVector_ENM_NIGH D_007C2DD0;
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983A40[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, MD* m, s32 b, s32 c);
u8* func_00164070(void* p);
void func_0095DE70(void* o);
void func_0095F0F0(void* o, s32 a);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
void func_0095E050(void* o);
CVector_ENM_NIGH func_001F9D00(MD* m);
CVector_ENM_NIGH func_001F9CF0(MD* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(MD* m, const CVector_ENM_NIGH& v);
s32 func_00680488();
void func_001FA2C0(M40* m, s32 ang);
CVector_ENM_NIGH func_008D0240(M40* m, void* v);
void func_0095F4D0(void* o, const CVector_ENM_NIGH& v, s32 a);
void func_001FA090(MD* m, f32 x, f32 y, f32 z);
void func_0095F8D0(void* o, s32 a, s32 b);
void func_0095F6F0(void* o, s32 a, s32 b, s32 c, f32 k);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983A40);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmReckLess_CStateSpawn_vfunc04_ENM_NIGH(u8* self) {
    s32 id;
    s32 r;
    u8* o = func_00164070(self);
    *(s32*)(o + 0xA34) = 1;
    *(s32*)(o + 0xA48) = 1;
    func_0095DE70(o);
    func_0095F0F0(o, 3);
    func_008D0250(o + 0xA90, D_007C2DD0);
    func_0095E050(o);
    *(s32*)(self + 0x64) = 0;
    s32 k = *(s32*)(o + 0x9E0);
    if (k == 0) {
        id = 0x29;
        MD m(((UnkVirt_009631A0*)o)->v24());
        func_001F9D70(&m, func_008D1D10(func_001F9D00(&m), func_008D29B0(func_001F9CF0(&m), 0.05f)));
        if ((u32)(*(s32*)(o + 0x9FC) - 1) < 2) {
            r = (s32)(60.0f * (4.656613e-10f * (f32)func_00680488()));
            if (0.5f < 4.656613e-10f * (f32)func_00680488()) r *= -1.0f;
            M40 rot;
            func_001FA2C0(&rot, (s32)(182.04445f * (f32)r));
            CVector_ENM_NIGH v = func_008D0240(&rot, o + 0xA70);
            func_0095F4D0(o, v, 0x7FFF);
            id = 0x2A;
            func_001FA090(&m, 1.5f, 1.5f, 1.5f);
        } else {
            func_0095F8D0(o, 0x1CAE, 0);
        }
        func_002AF780(GetMgr(), id, &m, 0, 1);
        f32 sc = 10.0f + 5.0f * (4.656613e-10f * (f32)func_00680488());
        if (*(s32*)(o + 0x9FC) != 3) {
            *(f32*)(o + 0xA90) = *(f32*)(o + 0xA70) * sc;
            *(f32*)(o + 0xA98) = *(f32*)(o + 0xA78) * sc;
        }
        *(f32*)(o + 0xA94) = 8.0f + 4.0f * (4.656613e-10f * (f32)func_00680488());
        *(s32*)(o + 0xA24) = 0;
        func_0095F6F0(o, 2, 1, 1, 0.2f);
        *(s32*)(self + 0x5C) = 0;
        func_0095F8D0(o, 0x536AE, 0);
    } else if (k == 1) {
        func_0095F6F0(o, 2, 1, 1, 0.2f);
        *(s32*)(self + 0x5C) = 1;
    } else if (k == 2) {
        func_0095F6F0(o, 0x1A, 1, 1, 0.2f);
        *(f32*)(o + 0xB1C) = 1.0f;
        *(s32*)(self + 0x5C) = 100;
    }
}
