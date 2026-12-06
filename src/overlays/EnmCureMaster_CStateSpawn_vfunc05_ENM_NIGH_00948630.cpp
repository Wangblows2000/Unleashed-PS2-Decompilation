/* t73: ENM_NIGH 0x00948630, 1768 bytes. State machine of an effect/helper object owned by a night enemy:
 * spawns a managed effect from a matrix, moves it, waits for it to end, then plays find/idle motions.
 * Field roles TENTATIVE. */
#include "common.h"
struct T517_00948630;
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_00517E30(void* d, const T517_00948630* s);
extern "C" void func_001FA0A0(void* m);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const T517_00948630* p) { func_00517E30(this, p); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
    CC_001FA490& operator=(const CC_001FA490& o) { func_001FA490(this, &o); return *this; }
};
struct Owner_00948630 {
    char pad0[0x520];
    CVector_ENM_NIGH v520;
    char pad530[0x9E4 - 0x530];
    s32 i9E4;
    char pad9E8[0xD64 - 0x9E8];
    s32 iD64;
    s32 iD68;
    s32 iD6C;
    char padD70[0x4];
    s32 iD74;
    char padD78[0x8];
    s32 iD80;
    char padD84[0xDA4 - 0xD84];
    s32 iDA4;
    char padDA8[0xF30 - 0xDA8];
    char aF30[0x40];
    char padF70[0x1064 - 0xF70];
    s32 i1064;
};
struct T_00948630 {
    char pad0[0x60];
    CVector_ENM_NIGH v60;
    CVector_ENM_NIGH v70;
    s32 state;
    s32 h84;
    char pad88[0x4];
    f32 f8C;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983980[];
extern u8 D_007C2DE0[];
extern char** D_00872D68;
extern char D_0097F628[];
extern char D_0097F630[];
extern char D_0097F638[];
Owner_00948630* func_00164070();
void func_001F9D70(CC_001FA490* m, const CVector_ENM_NIGH& v);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, CC_001FA490* mtx, s32 a, s32 b);
s32 func_002AF860(void* m, s32 h);
void func_002AFA30(void* m, s32 h, CC_001FA490* mtx);
char* func_002AFD00(void* m, s32 h);
void func_00922D30(Owner_00948630* o, s32 id, s32 f, s32 h);
s32 func_00922910(Owner_00948630* o);
void func_001FA090(CC_001FA490* m, f32 x, f32 y, f32 z);
void func_001FA0D0(CC_001FA490* m, f32 x, f32 y, f32 z);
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
void func_0091CB80(Owner_00948630* o, const char* n);
}
inline void* GetMgr_00948630() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983980);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmCureMaster_CStateSpawn_vfunc05_ENM_NIGH(T_00948630* s) {
    Owner_00948630* o = func_00164070();
    s32 st = s->state;
    if (st == 0) {
        CC_001FA490 m(D_007C2DE0);
        CVector_ENM_NIGH v(o->v520);
        v.y += 0.05f;
        func_001F9D70(&m, v);
        s->h84 = func_002AF780(GetMgr_00948630(), 0x29, &m, 0, 1);
        func_00922D30(o, 0x1CAE, 0, -1);
        o->iD64 = 1;
        o->iD68 = 1;
        CC_001FA490 m2(o->aF30);
        func_001FA0D0(&m2, 0.0f, 0.0f, 0.89f);
        o->i1064 = func_002AF780(GetMgr_00948630(), 0x45, &m2, 0, 0);
        s->state = 1;
    } else if (st == 1) {
        if (func_00922910(o)) {
            o->iD74 = 0;
            s->state = 100;
        }
    } else if (st == 10) {
        CC_001FA490 m;
        CVector_ENM_NIGH a;
        char* p = *D_00872D68;
        char* base = p ? *(char**)p : 0;
        CVector_ENM_NIGH b((const T517_00948630*)(base + 0x14C));
        func_001FA0A0(&m);
        func_001FA090(&m, 1.5f, 1.5f, 1.5f);
        func_001F9D70(&m, o->v520);
        func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 0.5f)));
        func_008D0250(s->v60, func_008D0240(m, CVector_ENM_NIGH(0.0f, 0.0f, 0.0f)));
        func_008D0250(s->v70, func_008D2A00(b, s->v60));
        Vec3_Normalize(s->v70);
        m = func_001FA410(func_008D1D10(s->v60, func_008D29A0(s->v70, s->f8C)));
        s->h84 = func_002AF780(GetMgr_00948630(), 0x34, &m, 0, 0);
        func_00922D30(o, 0x1CAE, 0, -1);
        s->state = 11;
    } else if (st == 11) {
        o->iD64 = 1;
        o->iD68 = 1;
        s->f8C = s->f8C - 0.2f;
        CC_001FA490 m = func_001FA410(func_008D1D10(s->v60, func_008D29A0(s->v70, s->f8C)));
        func_002AFA30(GetMgr_00948630(), s->h84, &m);
        if (s->f8C < -1.0f) {
            if (func_002AF860(GetMgr_00948630(), s->h84)) {
                char* r = func_002AFD00(GetMgr_00948630(), s->h84);
                *(u8*)(*(char**)(r + 4) + 0x23) = 1;
                s->state = 13;
            }
        }
    } else if (st == 13) {
        if (!func_002AF860(GetMgr_00948630(), s->h84)) {
            o->iDA4 = 0;
            s->state = 100;
        }
    } else if (st == 20) {
        o->iD64 = 1;
        o->iD68 = 1;
        s->state = 100;
    } else if (st == 100) {
        if (o->iD6C == 0) {
            if (o->i9E4 == 1) {
                func_0091CB80(o, D_0097F628);
            } else if (o->i9E4 == 2) {
                func_0091CB80(o, D_0097F630);
            } else {
                s->state = 200;
            }
        } else {
            s->state = 200;
        }
    } else if (st == 200) {
        func_0091CB80(o, D_0097F638);
    }
}
