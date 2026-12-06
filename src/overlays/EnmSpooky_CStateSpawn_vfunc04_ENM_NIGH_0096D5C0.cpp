#include "common.h"
struct T517_0096D5C0;
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_00517E30(void* d, const T517_0096D5C0* s);
extern "C" void func_001FA0A0(void* m);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const T517_0096D5C0* p) { func_00517E30(this, p); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
    CC_001FA490& operator=(const CC_001FA490& o) { func_001FA490(this, &o); return *this; }
};
class Owner_0096D5C0 {
public:
    char pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0x9E0 - 0x20];
    s32 i9E0;
    char pad9E4[0xA10 - 0x9E4];
    s32 iA10;
    char padA14[0xA20 - 0xA14];
    s32 iA20;
    char padA24[0xA2C - 0xA24];
    s32 iA2C;
    char padA30[0xA40 - 0xA30];
    s32 iA40;
    char padA44[0xA70 - 0xA44];
    CVector_ENM_NIGH vA70;
};
struct T_0096D5C0 {
    char pad0[0x60];
    CVector_ENM_NIGH v60;
    CVector_ENM_NIGH v70;
    s32 state;
    s32 h84;
    s32 i88;
    f32 f8C;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983AA0[];
extern char** D_00872D68;
extern const CVector_ENM_NIGH D_007C2DD0;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, CC_001FA490* mtx, s32 a, s32 b);
Owner_0096D5C0* func_00164070(void* p);
void func_009683B0(Owner_0096D5C0* o);
void func_009695F0(Owner_0096D5C0* o, s32 a);
void func_00968590(Owner_0096D5C0* o);
void func_00969BF0(Owner_0096D5C0* o, s32 a, s32 b, s32 c, f32 k);
void func_00969D60(Owner_0096D5C0* o, s32 a, s32 b);
void func_001F9D70(CC_001FA490* m, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_001F9CF0(const CC_001FA490& m);
CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D29A0(const CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_008D0240(const CC_001FA490& m, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void Vec3_Normalize(CVector_ENM_NIGH& v);
CC_001FA490 func_001FA410(const CVector_ENM_NIGH& v);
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
extern "C" void EnmSpooky_CStateSpawn_vfunc04_ENM_NIGH(T_0096D5C0* s) {
    Owner_0096D5C0* o = func_00164070(s);
    o->iA20 = 1;
    o->iA2C = 1;
    func_009683B0(o);
    func_009695F0(o, 0);
    func_008D0250(o->vA70, D_007C2DD0);
    func_00968590(o);
    s->i88 = 0;
    s->state = 0;
    s->f8C = 1.5f;
    s->h84 = -1;
    s32 st = o->i9E0;
    if (st == 0) {
        o->iA10 = 1;
        CC_001FA490 m(o->v24());
        func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 0.05f)));
        func_002AF780(GetMgr(), 0x29, &m, 0, 1);
        func_00969BF0(o, 0x19, 0, 1, 0.2f);
        func_00969D60(o, 0x1CAE, 0);
        s->state = 0;
    } else if (st == 1) {
        o->iA40 = 1;
        CC_001FA490 m(o->v24());
        char* p = *D_00872D68;
        char* base = p ? *(char**)p : 0;
        CVector_ENM_NIGH w((const T517_0096D5C0*)(base + 0x14C));
        func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 0.5f)));
        func_008D0250(s->v60, func_008D0240(m, CVector_ENM_NIGH(0.0f, 0.0f, 0.0f)));
        func_008D0250(s->v70, func_008D2A00(w, s->v60));
        Vec3_Normalize(s->v70);
        m = func_001FA410(func_008D1D10(s->v60, func_008D29A0(s->v70, s->f8C)));
        s->h84 = func_002AF780(GetMgr(), 0x34, &m, 0, 0);
        func_00969BF0(o, 0xB, 1, 1, 0.2f);
        func_00969D60(o, 0x1CAE, 0);
        s->state = 1;
    } else if (st == 2) {
        func_00969BF0(o, 0xB, 1, 1, 0.2f);
        s->state = 100;
    }
    func_00969D60(o, 0x437AE, 0);
}
