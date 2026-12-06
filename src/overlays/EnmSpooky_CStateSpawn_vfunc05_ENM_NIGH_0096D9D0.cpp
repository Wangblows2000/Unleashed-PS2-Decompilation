#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct MR { f32 m[16]; };
struct Self { u8 p0[0x60]; CVector_ENM_NIGH v60; CVector_ENM_NIGH v70; s32 i80; s32 i84; u8 p88[4]; f32 f8C; };
struct O { u8 p0[0xA0C]; s32 iA0C; u8 pA10[0xA20 - 0xA10]; s32 iA20; u8 pA24[0xA40 - 0xA24]; s32 iA40; u8 pA44[0xA70 - 0xA44]; CVector_ENM_NIGH vA70; };
struct P23 { u8 p[0x23]; u8 b23; };
struct R4 { u8 p[4]; P23* p4; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983AA0[];
extern char D_00982618[];
extern char D_00982620[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void*, s32);
void func_002AFA30(void*, s32, MR*);
R4* func_002AFD00(void*, s32);
O* func_00164070(Self*);
void func_001F94D0(CVector_ENM_NIGH*, f32);
s32 func_00969840(O*);
s32 func_00969B80(O*);
void func_009695F0(O*, s32);
void func_00968ED0(O*, const char*);
CVector_ENM_NIGH func_008D29A0(const CVector_ENM_NIGH&, f32);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH&, const CVector_ENM_NIGH&);
void func_001FA410(MR*, const CVector_ENM_NIGH&);
}
inline void* GetMgr2() {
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
extern "C" void EnmSpooky_CStateSpawn_vfunc05_ENM_NIGH(Self* self) {
    O* o = func_00164070(self);
    s32 st = self->i80;
    if (st == 0) {
        func_001F94D0(&o->vA70, 0.92f);
        if (func_00969840(o)) self->i80 = 100;
    } else if (st == 1) {
        o->iA20 = 1;
        self->f8C -= 0.2f;
        MR m;
        func_001FA410(&m, func_008D1D10(self->v60, func_008D29A0(self->v70, self->f8C)));
        func_002AFA30(GetMgr2(), self->i84, &m);
        if (self->f8C < -1.0f) {
            if (func_002AF860(GetMgr2(), self->i84)) {
                o->iA40 = 0;
                R4* r = func_002AFD00(GetMgr2(), self->i84);
                r->p4->b23 = 1;
                self->i80 = 100;
            }
        }
    } else if (st == 100) {
        func_009695F0(o, 0);
        o->iA0C = 0;
        if (func_00969840(o)) {
            if (func_00969B80(o)) func_00968ED0(o, D_00982618);
            else func_00968ED0(o, D_00982620);
        }
    }
}
