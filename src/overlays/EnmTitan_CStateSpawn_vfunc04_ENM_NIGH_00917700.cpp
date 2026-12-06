/* t73: ENM_NIGH 0x00917700, 1536 bytes. Entry of a night enemy appearance state: resets parameters, clears the
 * effect handle list, spawns four managed effects at two bones (two orientations each) and records their
 * handles, then starts the appear motion. Field roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_001FA0A0(void* m);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
};
struct It_00917700 {
    void* p;
    It_00917700(void* q) : p(q) {}
};
class Owner_00917700 {
public:
    char pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    void* p594;
    char pad598[0x9E0 - 0x598];
    s32 i9E0;
    char pad9E4[0x1090 - 0x9E4];
    CVector_ENM_NIGH v1090;
    char pad10A0[0x1118 - 0x10A0];
    char a1118[0x4];
    char a111C[0x4];
    void* p1120;
    char pad1124[0x1140 - 0x1124];
    s32 i1140;
    s32 i1144;
    char pad1148[0x1150 - 0x1148];
    s32 i1150;
    char pad1154[0x1184 - 0x1154];
    s32 i1184;
};
struct T_00917700 {
    char pad0[0x5C];
    s32 state;
    s32 i60;
    s32 i64;
    s32 i68;
    f32 f6C;
    char pad70[0x4];
    s32 i74;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983720[];
extern const CVector_ENM_NIGH D_007C2DD0;
extern char D_00979858[];
extern char D_00979868[];
Owner_00917700* func_00164070();
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
void func_00912BB0(Owner_00917700* o);
void func_00912D90(Owner_00917700* o, s32 a);
void func_00911070(Owner_00917700* o);
void func_00910C30(Owner_00917700* o);
It_00917700 func_008F49E0(void* list, const It_00917700& a, const It_00917700& b);
s32 func_0039CCF0(void* o, const char* n, CC_001FA490* out, CC_001FA490* m);
CVector_ENM_NIGH func_001F9CF0(const CC_001FA490& m);
CVector_ENM_NIGH func_001F9C90(const CC_001FA490& m);
CVector_ENM_NIGH func_001F9CA0(const CC_001FA490& m);
CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(CC_001FA490* m, const CVector_ENM_NIGH& v);
void func_001FA090(CC_001FA490* m, f32 x, f32 y, f32 z);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, CC_001FA490* mtx, void* a, s32 b);
It_00917700 func_008F9630(void* list, const It_00917700& pos, const s32& v);
void func_00278B40(Owner_00917700* o, const CVector_ENM_NIGH& v);
void func_00913110(Owner_00917700* o, s32 a, s32 b, s32 c, f32 f);
f32 func_00912E20(Owner_00917700* o, CVector_ENM_NIGH v);
void func_00914400(Owner_00917700* o, s32 id, s32 a);
}
inline void* GetMgr_00917700() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983720);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmTitan_CStateSpawn_vfunc04_ENM_NIGH(T_00917700* s) {
    Owner_00917700* o = func_00164070();
    o->i1140 = 1;
    o->i1144 = 1;
    o->i1150 = 1;
    func_008D0250(o->v1090, D_007C2DD0);
    func_00912BB0(o);
    func_00912D90(o, 0);
    func_00911070(o);
    func_00910C30(o);
    s->i68 = 0;
    s->f6C = 0.1f;
    s->i74 = 0;
    s->i64 = 0;
    func_008F49E0(o->a1118, It_00917700(o->p1120), It_00917700(o->a111C));
    const char* names[2] = {D_00979858, D_00979868};
    for (u32 i = 0; i < 2; i++) {
        u32 j;
        const char* nm = names[i];
        for (j = 0; j < 2; j++) {
            CC_001FA490 out;
            CC_001FA490 m(o->v24());
            func_0039CCF0(o->p594, nm, &out, &m);
            CVector_ENM_NIGH a;
            CVector_ENM_NIGH b;
            CVector_ENM_NIGH c;
            CVector_ENM_NIGH d;
            if (j == 0) {
                func_008D0250(a, func_001F9CF0(out));
                func_008D0250(b, func_001F9C90(out));
                func_008D0250(d, func_001F9D00(out));
                func_001F9D70(&out, func_008D1D10(func_008D1D10(d, func_008D29B0(b, 0.3f)), func_008D29B0(a, 0.3f)));
            } else {
                func_008D0250(a, func_001F9CF0(out));
                func_008D0250(c, func_001F9CA0(out));
                func_008D0250(d, func_001F9D00(out));
                func_001F9D70(&out, func_008D1D10(func_008D1D10(d, func_008D29B0(c, 0.3f)), func_008D29B0(a, 0.3f)));
            }
            func_001FA090(&out, 2.5f, 3.0f, 2.5f);
            s32 h = -1;
            h = func_002AF780(GetMgr_00917700(), 0x27, &out, o, 0);
            func_008F9630(o->a1118, It_00917700(o->p1120), h);
        }
    }
    o->i1184 = 1;
    CVector_ENM_NIGH p(o->v520);
    if (o->i9E0 == 0) {
        p.y += 100.0f;
        func_00278B40(o, p);
        func_00913110(o, 0xE, 1, 0, 1.0f);
        s->state = 0;
    } else if (o->i9E0 == 1) {
        p.y = func_00912E20(o, p);
        func_00278B40(o, p);
        func_00913110(o, 0xD, 0, 0, 1.0f);
        CC_001FA490 m;
        func_001FA0A0(&m);
        CVector_ENM_NIGH r(o->v520);
        r.y += 0.05f;
        func_001F9D70(&m, r);
        func_001FA090(&m, 2.0f, 2.0f, 2.0f);
        s->i60 = func_002AF780(GetMgr_00917700(), 0x39, &m, 0, 1);
        func_00914400(o, 0x11CAE, 0);
        s->state = 2;
    } else {
        s->state = 3;
    }
}
