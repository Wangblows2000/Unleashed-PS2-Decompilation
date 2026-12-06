/* t73: ENM_NIGH 0x0090E780, 1420 bytes. Per-frame state machine of a night enemy death/explosion sequence:
 * spawns managed effects at random bones, then removes the enemy. Field roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
};
class Owner_0090E780 {
public:
    char pad0[0x4];
    u16 u4;
    char pad6[0x1C - 0x6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0xC4 - 0x20];
    s32 iC4;
    char padC8[0x520 - 0xC8];
    char a520[0x10];
    char pad530[0x594 - 0x530];
    void* p594;
    char pad598[0x9D8 - 0x598];
    s32 i9D8;
    s32 i9DC;
    char pad9E0[0x9F8 - 0x9E0];
    s32 i9F8;
    char pad9FC[0xA00 - 0x9FC];
    s32 iA00;
    char padA04[0xA96 - 0xA04];
    s8 bA96;
    char padA97[0xC60 - 0xA97];
    void* pC60;
    char padC64[0xCC4 - 0xC64];
    s32 iCC4;
    char padCC8[0xD00 - 0xCC8];
    CVector_ENM_NIGH vD00;
    char padD10[0xD64 - 0xD10];
    u8 bD64;
    char padD65[0xD88 - 0xD65];
    s32 iD88;
    char padD8C[0xD90 - 0xD8C];
    s32 iD90;
    char padD94[0xDA8 - 0xD94];
    s32 iDA8;
    s32 iDAC;
};
struct T_0090E780 {
    char pad0[0x5C];
    s32 state;
    f32 f60;
    f32 f64;
    f32 f68;
};
extern "C" {
extern f32 D_0087006C;
extern f32 D_008705D0;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009836D0[];
extern char D_00978B08[];
extern char D_00978B10[];
extern char D_00978B18[];
extern char D_00978B20[];
extern char D_00978B28[];
Owner_0090E780* func_00164070();
f32* func_00164090(T_0090E780* s);
void func_001F94D0(CVector_ENM_NIGH& v, f32 f);
char* func_002EE080();
void func_00909EB0(Owner_0090E780* o, s32 a, s32 b, s32 c, f32 f);
void func_001F9D70(CC_001FA490* m, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_001F9CF0(const CC_001FA490& m);
CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001FA090(CC_001FA490* m, f32 x, f32 y, f32 z);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, CC_001FA490* mtx, s32 a, s32 b);
s32 func_00405D70(s32 id);
void func_0090A050(Owner_0090E780* o, s32 a);
void func_0090A1C0(Owner_0090E780* o, s32 id);
s32 func_00909E80(Owner_0090E780* o);
s32 func_00680488();
s32 func_0039CCF0(void* o, const char* n, CC_001FA490* out, CC_001FA490* m);
void func_00405E10(CC_001FA490* m);
void func_0041B9C0(s32 a, void* p, s32 b, s32 c, s8 d);
void func_00909DD0(Owner_0090E780* o, s32 a);
s32 func_003BFB10(void* p);
void func_002F9530(Owner_0090E780* o);
void func_00908D30(Owner_0090E780* o);
void func_00909450(Owner_0090E780* o, const char* n);
}
inline void* GetMgr_0090E780() {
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
extern "C" void EnmBigMother_CStateDeath_vfunc05_ENM_NIGH(T_0090E780* s) {
    s32 flag;
    s32 id;
    Owner_0090E780* o = func_00164070();
    func_001F94D0(o->vD00, 0.9f);
    f32 dt = D_0087006C * *func_00164090(s);
    flag = 0;
    s->f64 += dt;
    if (s->f64 > *(f32*)(func_002EE080() + 0x28) || o->iDAC) {
        if (s->state < 3 || s->state == 300) {
            s->f68 = 0.0f;
            flag = 1;
            s->state = 3;
        }
    }
    s32 st = s->state;
    if (st == 0) {
        func_00909EB0(o, 7, 0, 0, 0.2f);
        s->state = 2;
    } else if (st == 1) {
        func_00909EB0(o, 9, 0, 0, 0.2f);
        s->state = 2;
    } else if (st == 2) {
        s->f60 += dt;
        if (s->f60 > 0.7f) {
            o->iDA8 = 1;
            CC_001FA490 m(o->v24());
            func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 0.1f)));
            func_001FA090(&m, 2.5f, 2.5f, 2.5f);
            id = o->iCC4;
            func_002AF780(GetMgr_0090E780(), func_00405D70(id), &m, 0, 1);
            func_0090A050(o, 1);
            s->f60 = 0.0f;
            s->state = 300;
            func_0090A1C0(o, 0x83CAE);
        }
    } else if (st == 300) {
        if (func_00909E80(o) && o->iD90) {
            func_00909EB0(o, 0xA, 0, 0, 0.2f);
            s->state = 3;
        }
    } else if (st == 3) {
        f32 d = D_0087006C * *func_00164090(s);
        s->f68 -= d;
        if (s->f68 <= 0.0f) {
            const char* names[4] = {D_00978B08, D_00978B10, D_00978B18, D_00978B20};
            CC_001FA490 out;
            CC_001FA490 m(o->v24());
            func_0039CCF0(o->p594, names[(s32)(4.0f * (4.656613e-10f * (f32)func_00680488()))], &out, &m);
            func_001FA090(&out, 2.0f, 2.0f, 2.0f);
            func_002AF780(GetMgr_0090E780(), 0x2A, &out, 0, 1);
            s->f68 = 0.3f + 0.5f * (4.656613e-10f * (f32)func_00680488());
            func_0090A1C0(o, 0x11CAE);
        }
        if (func_00909E80(o) || flag) {
            if (o->iA00 == 1) {
                CC_001FA490 m(o->v24());
                func_00405E10(&m);
            }
            func_0090A1C0(o, 0x11CAE);
            func_0041B9C0(6, o->a520, o->i9D8, 0, o->bA96);
            o->iD88 = 0;
            func_00909DD0(o, 2);
            s->state = 4;
        }
    } else if (st == 4) {
        if (o->i9DC == 0) {
            if (!func_003BFB10(o->pC60)) {
                if (o->i9F8) func_002F9530(o);
                func_00908D30(o);
                o->u4 |= 1;
            }
        } else {
            if (o->i9DC > 0) o->i9DC--;
            if (o->iC4) o->bD64 = 1;
            func_00909450(o, D_00978B28);
            func_00908D30(o);
        }
    }
}
