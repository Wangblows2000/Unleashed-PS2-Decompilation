#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q_008F28F0 { f32 x, y, z, w; Q_008F28F0() {} };
struct M_008F28F0 {
    f32 m[16];
    M_008F28F0() {}
    M_008F28F0(const M_008F28F0& o) { func_001FA490(this, &o); }
    M_008F28F0& operator=(const M_008F28F0& o) { func_001FA490(this, &o); return *this; }
};
struct Mdl_008F28F0 { u8 pad[0xF0]; u8* pF0; };
class O_008F28F0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual M_008F28F0* v24();
    u8 pad20[0xD8 - 0x20];
    void* pD8;
    u8 padDC[0x520 - 0xDC];
    CVector_ENM_DAY v520;
    u8 pad530[0x548 - 0x530];
    s32 i548;
    u8 pad54C[0x594 - 0x54C];
    Mdl_008F28F0* p594;
    u8 pad598[0xBA0 - 0x598];
    CVector_ENM_DAY vBA0;
    u8 padBB0[0xBDC - 0xBB0];
    s32 iBDC;
};
extern "C" void* D_0093FA08[];
extern "C" Q_008F28F0 D_007C2DC0;
extern "C" M_008F28F0 D_007C2DE0;
extern "C" s32 func_0039CCA0(void* p, void* name);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" s32 func_00279020(O_008F28F0* o, const CVector_ENM_DAY* v);
extern "C" s32 func_00279060(O_008F28F0* o, s32 a, s32 b, s32 c);
extern "C" s32 func_002AEC70(void* p, CVector_ENM_DAY* v, f32 r);
extern "C" M_008F28F0 func_001FA2C0(s32 yaw);
extern "C" void Matrix4_Multiply_InPlace(M_008F28F0* d, const M_008F28F0* s);
extern "C" CVector_ENM_DAY func_001F9C80(const M_008F28F0* m);
extern "C" Q_008F28F0 func_001F8BE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" M_008F28F0 func_001F8A30(const Q_008F28F0* q);
extern "C" CVector_ENM_DAY func_008D5DE0(const M_008F28F0* m, const CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" M_008F28F0 func_001FA500(const M_008F28F0* a, const M_008F28F0* b);
extern "C" void func_001F9F50(M_008F28F0* m, s32 yaw);
extern "C" void func_00517810(void* p, M_008F28F0* m);
extern "C" void func_008F28F0(O_008F28F0* self) {
    if (!self->p594) return;
    u8* q = self->p594->pF0;
    if (!q) return;
    u8* bone = q + func_0039CCA0(self->p594, D_0093FA08[0]) * 0x30 + 0x10;
    CVector_ENM_DAY a(self->vBA0);
    CVector_ENM_DAY b(self->vBA0);
    CVector_ENM_DAY c(self->v520);
    a.y = c.y;
    s32 t = func_00279020(self, &func_008D0AE0(&a, &c));
    s32 yaw = func_00279060(self, self->i548, t, 0x4000);
    if (self->iBDC == 0) {
        self->iBDC = (bool)((yaw < 0 ? -yaw : yaw) >= 0x1777);
    } else {
        self->iBDC = (bool)!func_002AEC70(self->pD8, &a, 8.0f);
    }
    Q_008F28F0 rot = D_007C2DC0;
    if (!(b.y - 1.2f < c.y)) {
        M_008F28F0 m = *self->v24();
        Matrix4_Multiply_InPlace(&m, &func_001FA2C0(yaw));
        CVector_ENM_DAY fwd = func_001F9C80(&m);
        Q_008F28F0 side = func_001F8BE0(&fwd, &CVector_ENM_DAY(0.0f, 0.0f, 1.0f));
        CVector_ENM_DAY n = func_001F93C0(&CVector_ENM_DAY(func_008D0AE0(&b, &c)));
        func_008CF260(&n, func_008D5DE0(&func_001F8A30(&side), &n));
        rot = func_001F8BE0(&CVector_ENM_DAY(0.0f, 0.0f, 1.0f), &n);
    }
    M_008F28F0 m3 = D_007C2DE0;
    m3 = func_001FA500(&func_001F8A30(&rot), &m3);
    func_001F9F50(&m3, yaw);
    func_00517810(bone, &m3);
}
