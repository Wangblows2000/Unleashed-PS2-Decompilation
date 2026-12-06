#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* m, void* p);
struct MD { char b[0x40]; MD(void* p) { func_001FA490(this, p); } };
class UnkVirt_00965810 {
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
struct Mgr2 { u8 active; void* q; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983AA0[];
extern Mgr2* D_00873264;
extern s8 D_0087414C;
extern u8 D_009832E0[];
extern u8 D_00983AB0[];
extern u8 D_00982620[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFA30(void* m, s32 id, MD* p);
void func_002AFC50(void* m, s32 id);
void func_002C5000(void* q, s32 h, s32 a, s32 b);
u8* func_00164070(void* p);
f32* func_00164090(void* p);
CVector_ENM_NIGH func_001F9D00(MD* m);
CVector_ENM_NIGH func_001F9CF0(MD* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(MD* m, const CVector_ENM_NIGH& v);
u8* func_002EE8F0();
u8* func_002EE740();
void func_00969BF0(void* o, s32 a, s32 b, s32 c, f32 k);
s32 func_00969840(void* o);
void func_00968ED0(void* o, void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983AA0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
inline Mgr2* GetMgr2() {
    if (!D_00873264) {
        if (!D_0087414C) {
            func_002C2510(D_009832E0);
            func_00539F80(D_009832E0, (void*)func_002C2570, D_00983AB0);
            D_0087414C = 1;
        }
        D_00873264 = (Mgr2*)D_009832E0;
    }
    return D_00873264;
}
inline void StopSe(s32& r) {
    s32 h = r;
    if (h != -1) {
        Mgr2* p = GetMgr2();
        if (p && p->active && p->q) func_002C5000(p->q, h, -1, -1);
        r = -1;
    }
}
extern "C" void EnmSpooky_CStatePiyori_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    s32 st = *(s32*)(self + 0x60);
    if (st == 0) {
        if (func_002AF860(GetMgr(), *(s32*)(self + 0x64))) {
            MD m(((UnkVirt_00965810*)o)->v24());
            func_001F9D70(&m, func_008D1D10(func_001F9D00(&m), func_008D29B0(func_001F9CF0(&m), 0.6f)));
            func_002AFA30(GetMgr(), *(s32*)(self + 0x64), &m);
        }
        f32 lim;
        if (*(s32*)(o + 0x9E8) != 0) {
            lim = *(f32*)(func_002EE8F0() + 0x24);
        } else {
            lim = *(f32*)(func_002EE740() + 0x24);
        }
        *(f32*)(self + 0x5C) = *(f32*)(self + 0x5C) + 0.016666668f * *func_00164090(self);
        if (*(f32*)(self + 0x5C) > lim) {
            if (func_002AF860(GetMgr(), *(s32*)(self + 0x64))) {
                func_002AFC50(GetMgr(), *(s32*)(self + 0x64));
            }
            func_00969BF0(o, 0x13, 0, 0, 0.2f);
            *(s32*)(self + 0x60) = 1;
        } else if (*(f32*)(self + 0x5C) > lim / 2.0f) {
            if (*(s32*)(self + 0x68) != -1) {
                StopSe(*(s32*)(self + 0x68));
            }
        }
    } else if (st == 1) {
        if (func_00969840(o)) {
            *(s32*)(o + 0xA40) = 0;
            func_00968ED0(o, D_00982620);
        }
    }
}
