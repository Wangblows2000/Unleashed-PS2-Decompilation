#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 { char b[0x40]; };
class UnkVirt_0095A4A0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839E0[];
extern SndMgr* D_00873264;
extern s8 D_0087414C;
extern u8 D_009832E0[];
extern u8 D_009839F0[];
extern u8 D_00980648[];
extern u8 D_00980650[];
extern u8 D_00980658[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFA30(void* m, s32 id, M40* mtx);
void func_002AFC50(void* m, s32 id);
void func_002C5000(void* p, s32 a, s32 id, s32 b);
UnkVirt_0095A4A0* func_00164070(void* p);
f32* func_00164090(void* p);
u8* func_002EF490();
void func_001FA490(M40* d, const void* s);
CVector_ENM_NIGH func_001F9D00(const M40* m);
CVector_ENM_NIGH func_001F9CF0(const M40* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(M40* m, const CVector_ENM_NIGH& v);
void func_00932160(void* p, s32 a, s32 b, s32 c, s32 d, f32 k);
s32 func_00922910(void* p);
s32 func_00921960(void* p, void* q, f32 k);
s32 func_00922850(void* p, f32 k);
void func_00931600(void* p, void* q);
void func_009317F0(void* p, s32 a);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839E0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
static inline SndMgr* Mgr3() {
    if (!D_00873264) {
        if (!D_0087414C) {
            func_002C2510(D_009832E0);
            func_00539F80(D_009832E0, (void*)func_002C2570, D_009839F0);
            D_0087414C = 1;
        }
        D_00873264 = (SndMgr*)D_009832E0;
    }
    return D_00873264;
}
static inline void StopSnd(s32 id, u8* self) {
    if (id != -1) {
        SndMgr* m = Mgr3();
        if (m && m->u0 && m->u4) func_002C5000(m->u4, id, -1, -1);
        *(s32*)(self + 0x68) = -1;
    }
}
extern "C" void EnmThunderMaster_CStatePiyori_vfunc05_ENM_NIGH(u8* self) {
    UnkVirt_0095A4A0* o = func_00164070(self);
    s32 st = *(s32*)(self + 0x60);
    if (st == 0) {
        if (func_002AF860(GetMgr(), *(s32*)(self + 0x64))) {
            M40 m;
            func_001FA490(&m, o->v24());
            func_001F9D70(&m, func_008D1D10(func_001F9D00(&m), func_008D29B0(func_001F9CF0(&m), 2.0f)));
            func_002AFA30(GetMgr(), *(s32*)(self + 0x64), &m);
        }
        func_009317F0(o, 1);
        *(f32*)((u8*)o + 0xD54) = *(f32*)(func_002EF490() + 0x44);
        *(f32*)(self + 0x5C) += 0.016666668f * *func_00164090(self);
        if (*(f32*)(self + 0x5C) > *(f32*)(func_002EF490() + 0x40)) {
            if (func_002AF860(GetMgr(), *(s32*)(self + 0x64))) {
                func_002AFC50(GetMgr(), *(s32*)(self + 0x64));
            }
            func_00932160(o, 0x22, 0, 0, 0, 0.2f);
            *(s32*)(self + 0x60) = 1;
            return;
        }
        if (*(f32*)(self + 0x5C) > *(f32*)(func_002EF490() + 0x40) / 2.0f) {
            s32 id = *(s32*)(self + 0x68);
            if (id != -1) StopSnd(id, self);
        }
    } else if (st == 1) {
        if (func_00922910(o)) {
            if (func_00921960(o, (u8*)o + 0xCC0, *(f32*)(func_002EF490() + 0x20)) == 1) {
                func_00931600(o, D_00980658);
            } else if (func_00922850(o, *(f32*)((u8*)o + 0x9EC))) {
                func_00931600(o, D_00980650);
            } else {
                func_00931600(o, D_00980648);
            }
        }
    }
}
