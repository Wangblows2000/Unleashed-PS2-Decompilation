#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_00517E30(CVector_ENM_DAY* v, const void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q8E2320 { f32 v[4]; };
struct M8E2320 { f32 m[16]; };
extern "C" {
extern u8 D_007C2DE0[];
CVector_ENM_DAY func_008E2590(const void* a, const void* b);
void func_001FA490(M8E2320* d, const void* s);
void* func_001F8060(void* o);
void func_001F7560(void* p, M8E2320* m);
void func_001F9F50(M8E2320* m, s32 a);
void func_001F9EC0(M8E2320* m, s32 a);
CVector_ENM_DAY func_001F9C80(const M8E2320* m);
CVector_ENM_DAY func_008CF260(void* d, const CVector_ENM_DAY& s);
void func_001F94D0(void* v, f32 f);
void func_001F92E0(void* v, const void* w);
Q8E2320 func_00516E40(const void* p);
void func_00278400(void* o, void* p, const CVector_ENM_DAY& v, const Q8E2320& q, f32 f);
void func_008E2910(void* o);
void func_001F7BD0(void* o, s32 a, s32 b);
}
class UnkVirt_008E2320 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
};
struct O8E2320 {
    u8 pad0[0x99C];
    u8 v99C[0x9A8 - 0x99C];
    u8 v9A8[0x9DC - 0x9A8];
    s32 i9DC;
    u8 pad9E0[0x9E8 - 0x9E0];
    f32 f9E8;
    f32 f9EC;
    f32 f9F0;
    u8 pad9F4[0x9F8 - 0x9F4];
    f32 f9F8;
    f32 f9FC;
    f32 fA00;
    u8 padA04[0xA0C - 0xA04];
    f32 fA0C;
    f32 fA10;
    f32 fA14;
    u8 padA18[0xAD0 - 0xA18];
    u8 vAD0[0x10];
    u8 vAE0[0x10];
};
extern "C" void func_008E2320(O8E2320* self) {
    if (!self->i9DC) {
        func_008E2590(self->vAD0, self->v99C);
    } else {
        M8E2320 m;
        func_001FA490(&m, D_007C2DE0);
        func_001F7560(func_001F8060(self), &m);
        func_001F9F50(&m, (s32)(182.04445f * self->f9F8));
        func_001F9EC0(&m, (s32)(182.04445f * self->f9FC));
        func_008CF260(self->vAD0, func_001F9C80(&m));
        func_001F94D0(self->vAD0, self->fA00);
        func_001F92E0(self->vAD0, &CVector_ENM_DAY(self->v99C));
    }
    M8E2320 m2;
    func_001FA490(&m2, D_007C2DE0);
    func_001F9F50(&m2, (s32)(182.04445f * self->fA0C));
    func_001F9EC0(&m2, (s32)(182.04445f * self->fA10));
    func_008CF260(self->vAE0, func_001F9C80(&m2));
    func_001F94D0(self->vAE0, self->fA14);
    func_001F92E0(self->vAE0, self->vAD0);
    if (self->f9EC == 0.0f) self->f9EC = 360.0f;
    if (self->f9F0 == 0.0f || self->f9F0 == 3.0f) self->f9F0 = 30.0f;
    func_00278400(self, self, CVector_ENM_DAY(self->v99C), func_00516E40(self->v9A8), self->f9E8);
    ((UnkVirt_008E2320*)self)->v40();
    func_008E2910(self);
    func_001F7BD0(self, 2, 0x10003E8);
    func_008E2910(self);
}
