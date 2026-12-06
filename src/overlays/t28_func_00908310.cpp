#include "common.h"
struct V3 { u8 raw[0xC]; };
struct Q4 { u8 raw[0x10]; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const V3* in);
    CVector_ENM_NIGH(f32 s) : x(s), y(s), z(s) {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_00517E30(CVector_ENM_NIGH* out, const V3* in);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const V3* in) { func_00517E30(this, in); }
struct Qt {
    f32 x, y, z, w;
    Qt(const Q4* in);
};
extern "C" void func_00516E40(Qt* out, const Q4* in);
inline Qt::Qt(const Q4* in) { func_00516E40(this, in); }
struct Mtx { f32 m[16]; };
struct Q2 { f32 x, y, z, w; };
struct S {
    u8 pad0[0x4D0];
    u8 m4D0[0x530 - 0x4D0];
    u8 m530[0x99C - 0x530];
    V3 v99C;
    Q4 q9A8;
    u8 pad9B8[0x9D4 - 0x9B8];
    f32 f9D4;
    u8 pad9D8[4];
    s32 f9DC;
    u8 pad9E0[0x9F0 - 0x9E0];
    f32 f9F0;
    f32 f9F4;
    u8 pad9F8[0xA64 - 0x9F8];
    s32 fA64;
    s32 fA68;
    s32 fA6C;
    u8 padA70[0xC6C - 0xA70];
    u8 mC6C[0xCF0 - 0xC6C];
    u8 mCF0[0x10];
    u8 mD00[0x10];
    u8 mD10[0xD40 - 0xD10];
    s32 fD40;
    s32 fD44;
    s32 fD48;
    u8 padD4C[0xD60 - 0xD4C];
    s32 fD60;
    u8 fD64;
    u8 padD65[3];
    s32 fD68;
    u8 padD6C[4];
    f32 fD70;
    s32 fD74;
    f32 fD78;
    s32 fD7C;
    s32 fD80;
    s32 fD84;
    s32 fD88;
    s32 fD8C;
    s32 fD90;
    u8 padD94[0xDA4 - 0xD94];
    s32 fDA4;
    s32 fDA8;
    s32 fDAC;
};
struct G { u8 pad[0x1C]; f32 f1C; };
extern "C" u8 D_00880F30[];
extern "C" u8 D_00880F90[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007A7090[];
extern "C" G* func_002EE080();
extern "C" void func_00278A30(S* self, f32 k);
extern "C" void func_0041BBA0(void* p, s32 a, s32 b, s32 c);
extern "C" void func_001FA130(void* m, const CVector_ENM_NIGH& t, const Qt& r, const CVector_ENM_NIGH& s);
extern "C" void func_00278B20(S* self, V3* v);
extern "C" void func_00278B80(S* self, Q4* q);
extern "C" Mtx func_001F8A30(void* p);
extern "C" CVector_ENM_NIGH func_008D0240(const Mtx& m, void* v);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const void* b);
extern "C" s32 func_00909790(S* self, void* p);
extern "C" Q2 func_001F8AC0(void* axis, s32 a);
extern "C" void func_00278BB0(S* self, const Q2& q);
extern "C" void func_00279180(S* self);
extern "C" f32 func_00909FE0(S* self, f32 a, f32 b);
extern "C" void func_00908310(S* self) {
    func_00278A30(self, func_002EE080()->f1C);
    func_0041BBA0(self->mC6C, 6, self->f9DC, 0);
    {
        CVector_ENM_NIGH a(&self->v99C);
        func_001FA130(self->m4D0, a, Qt(&self->q9A8), CVector_ENM_NIGH(self->f9D4));
    }
    func_00278B20(self, &self->v99C);
    func_00278B80(self, &self->q9A8);
    func_008D0250(self->mCF0, &func_008D0240(func_001F8A30(self->m530), D_00880F30));
    self->fD80 = func_00909790(self, self->mCF0);
    func_00278BB0(self, func_001F8AC0(D_00880F90, self->fD80));
    func_00279180(self);
    func_008D0250(self->mD00, D_007C2DD0);
    func_008D0250(self->mD10, D_007A7090);
    self->fD40 = 0;
    self->fD44 = 0;
    self->fD48 = 0;
    self->fD88 = 0;
    self->fD84 = 0;
    self->fD90 = 0;
    self->fDA4 = 0;
    self->fD8C = 0;
    self->fD64 = 0;
    self->fDA8 = 0;
    self->fDAC = 0;
    self->fD60 = 0;
    self->fD68 = 0;
    self->fD70 = 0.5f;
    self->fD74 = 0;
    self->fD78 = func_00909FE0(self, self->f9F0, self->f9F4);
    self->fD7C = 0;
    self->fA64 = 0;
    self->fA68 = 0;
    self->fA6C = 0;
}
