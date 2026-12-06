/* t73: ENM_NIGH 0x00963B50, 1452 bytes. Per-frame state machine of a night enemy charge action: turns to the
 * target, spawns effects at growing size thresholds, then dashes. Field roles TENTATIVE. */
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
struct P594_00963B50 { char pad0[0x110]; f32 f110; char pad114[0x128 - 0x114]; s32 i128; };
class Owner_00963B50 {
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
    P594_00963B50* p594;
    char pad598[0x9EC - 0x598];
    s32 i9EC;
    char pad9F0[0xA24 - 0x9F0];
    s32 iA24;
    char padA28[0xA50 - 0xA28];
    s32 iA50;
    char padA54[0xA70 - 0xA54];
    CVector_ENM_NIGH vA70;
    char padA80[0xA90 - 0xA80];
    CVector_ENM_NIGH vA90;
    char padAA0[0xC10 - 0xAA0];
    char aC10[0x10];
    char padC20[0xDB4 - 0xC20];
    s32 iDB4;
};
struct T_00963B50 {
    char pad0[0x5C];
    s32 state;
    f32 f60;
    s32 i64;
    s32 i68;
};
extern "C" {
extern f32 D_0087006C;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983A40[];
extern char D_009816B0[];
Owner_00963B50* func_00164070();
f32* func_00164090(T_00963B50* s);
CVector_ENM_NIGH func_0095ED10(Owner_00963B50* o);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_0095F4D0(Owner_00963B50* o, const CVector_ENM_NIGH& v, s32 a);
f32 func_0039C0D0(P594_00963B50* p);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, void* mtx, s32 a, s32 b);
s32 func_00405D70(s32 id);
s32 func_00405DC0(s32 id);
s32 func_0095F380(Owner_00963B50* o);
void func_0095F6F0(Owner_00963B50* o, s32 a, s32 b, s32 c, f32 f);
char* func_002EE3E0();
char* func_002EE590();
void func_0095F390(Owner_00963B50* o, const CVector_ENM_NIGH& v, s32 a, f32 f);
f32 func_0095F940(Owner_00963B50* o);
void func_0095F8D0(Owner_00963B50* o, s32 id, s32 a);
void func_002F37D0(void* p);
void func_0095E930(Owner_00963B50* o, const char* n);
}
inline void* GetMgr_00963B50() {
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
inline bool Far_00963B50(Owner_00963B50* o) { f32 r = func_0039C0D0(o->p594); return o->p594->f110 > r - 8.0f; }
extern "C" void EnmReckLess_CStateAttack_vfunc05_ENM_NIGH(T_00963B50* s) {
    s32 id; s32 id2;
    Owner_00963B50* o = func_00164070();
    s32 st = s->state;
    if (st == 100) {
        CVector_ENM_NIGH d = func_008D2A00(o->v520, func_0095ED10(o));
        func_0095F4D0(o, d, 0x1555);
        if (Far_00963B50(o)) {
            id = o->iDB4; func_002AF780(GetMgr_00963B50(), func_00405D70(id), o->v24(), 0, 1);
            s->state = 0;
        }
    } else if (st == 0) {
        CVector_ENM_NIGH d = func_008D2A00(func_0095ED10(o), o->v520);
        func_0095F4D0(o, d, 0x1555);
        if (func_0095F380(o)) {
            func_0095F6F0(o, 0x1B, 1, 0, 0.2f);
            s->state = 1;
        }
    } else if (st == 1) {
        if (o->i9EC == 0) {
            func_0095F390(o, func_0095ED10(o), (s32)*(f32*)(func_002EE3E0() + 0x14), *(f32*)(func_002EE3E0() + 0xC));
        } else {
            func_0095F390(o, func_0095ED10(o), (s32)*(f32*)(func_002EE590() + 0x14), *(f32*)(func_002EE590() + 0xC));
        }
        f32 lim;
        if (o->i9EC) {
            lim = *(f32*)(func_002EE590() + 0x2C);
        } else {
            lim = *(f32*)(func_002EE3E0() + 0x2C);
        }
        s->f60 += D_0087006C * *func_00164090(s);
        if (func_0095F940(o) <= lim || s->f60 > 7.0f) {
            func_0095F6F0(o, 4, 0, 0, 0.2f);
            s->state = 2;
        }
        P594_00963B50* p = o->p594;
        f32 h = p->f110;
        h = h / 30.0f;
        if (s->i68 != p->i128) {
            s->i68 = p->i128;
            s->i64 = 0;
        }
        f32 th[2] = {0.25f, 0.5f};
        if (s->i64 != 2 && h >= th[s->i64]) {
            CC_001FA490 m(o->v24());
            id2 = o->iDB4; func_002AF780(GetMgr_00963B50(), func_00405DC0(id2), &m, 0, 1);
            func_0095F8D0(o, 0x36AE, 0);
            s->i64++;
        }
    } else if (st == 2) {
        if (o->p594->f110 > 10.0f) {
            f32 k = 17.0f;
            o->vA90.x = o->vA70.x * k;
            o->vA90.z = o->vA70.z * k;
            o->vA90.y = 3.0f;
            o->iA24 = 0;
            func_002F37D0(o->aC10);
            o->iA50 = 1;
            func_0095F8D0(o, 0x436AE, 0);
            s->state = 3;
        }
    } else if (st == 3) {
        if (o->i9EC == 0) {
            func_0095F4D0(o, func_008D2A00(func_0095ED10(o), o->v520), (s32)*(f32*)(func_002EE3E0() + 0x18));
        } else {
            func_0095F4D0(o, func_008D2A00(func_0095ED10(o), o->v520), (s32)*(f32*)(func_002EE590() + 0x18));
        }
        o->vA90.x *= 0.94f;
        o->vA90.z *= 0.94f;
        if (func_0095F380(o) && o->iA24) {
            o->iA50 = 0;
            func_0095E930(o, D_009816B0);
        }
    }
}
