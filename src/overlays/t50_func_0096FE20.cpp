#include "common.h"
struct MR { f32 m[16]; };
class UnkVirt_0096FE20 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class O : public UnkVirt_0096FE20 {
public:
    u8 p20[0x520 - 0x20]; u8 m520[0x9D8 - 0x520];
    s32 i9D8; u8 p9DC[0x9E4 - 0x9DC]; s32 i9E4; s32 i9E8; u8 p9EC[0x9FC - 0x9EC]; s32 i9FC;
    u8 pA00[0xA20 - 0xA00]; s32 iA20; u8 pA24[0xA44 - 0xA24]; s32 iA44;
    u8 pA48[0xAE8 - 0xA48]; s32 iAE8; u8 pAEC[0xC76 - 0xAEC]; s8 bC76;
};
struct Self { u8 p0[0x5C]; f32 f5C; s32 i60; };
struct G44 { u8 p[0x44]; f32 f44; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983AA0[];
extern char D_00982648[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32, void*, s32, s32);
O* func_00164070(Self*);
f32* func_00164090(Self*);
G44* func_002EE8F0();
G44* func_002EE740();
void func_001FA490(void* d, const void* s);
void func_00405E10(MR*);
void func_0041B9C0(s32, void*, s32, s32, s32);
void func_00969D60(O*, s32, s32);
void func_002F9530(O*);
void func_009686A0(O*);
void func_00969EE0(O*);
void func_00968ED0(O*, const char*);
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
extern "C" void EnmSpooky_CStateDeath_vfunc05_ENM_NIGH(Self* self) {
    O* o = func_00164070(self);
    f32 dt = 0.016666668f * *func_00164090(self);
    s32 st = self->i60;
    if (st == 0) {
        f32 lim;
        if (o->i9E8) lim = func_002EE8F0()->f44;
        else lim = func_002EE740()->f44;
        self->f5C += dt;
        if (self->f5C > lim || o->iA44) {
            if (o->i9FC == 1) {
                MR m;
                func_001FA490(&m, o->v24());
                func_00405E10(&m);
            }
            MR n;
            func_001FA490(&n, o->v24());
            func_002AF780(GetMgr2(), 0x2A, &n, 0, 1);
            if (o->i9E8 == 0) {
                if (o->i9D8 != -1) func_0041B9C0(0x15, o->m520, o->i9D8, 0, o->bC76);
                else func_0041B9C0(0x15, o->m520, o->i9D8, 1, o->bC76);
            } else {
                if (o->i9D8 != -1) func_0041B9C0(0x16, o->m520, o->i9D8, 0, o->bC76);
                else func_0041B9C0(0x16, o->m520, o->i9D8, 1, o->bC76);
            }
            func_00969D60(o, 0x11CAE, 0);
            self->i60 = 1;
        }
    } else if (st == 1) {
        o->iA20 = 0;
        s32 c = o->iAE8;
        if (c == 0) {
            if (o->i9E4) func_002F9530(o);
            func_009686A0(o);
            *(u16*)((u8*)o + 4) |= 1;
        } else {
            if (c > 0) o->iAE8 = c - 1;
            func_009686A0(o);
            func_00969EE0(o);
            func_00968ED0(o, D_00982648);
        }
    }
}
