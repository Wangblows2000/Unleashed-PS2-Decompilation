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
    u8 pad9E0[0x9E8 - 0x9E0];
    s32 f9E8;
    u8 pad9EC[0x9F0 - 0x9EC];
    f32 f9F0;
    f32 f9F4;
    u8 pad9F8[0xA0C - 0x9F8];
    s32 fA0C, fA10, fA14, fA18, fA1C, fA20, fA24, fA28, fA2C, fA30;
    u8 padA34[0xA3C - 0xA34];
    s32 fA3C, fA40, fA44, fA48;
    u8 padA4C[4];
    u8 mA50[0x10];
    u8 mA60[0x10];
    u8 mA70[0x10];
    u8 mA80[0x10];
    u8 padA90[0xAB0 - 0xA90];
    s32 fAB0, fAB4, fAB8;
    u8 padABC[4];
    s32 fAC0;
    u8 padAC4[0xACC - 0xAC4];
    f32 fACC, fAD0, fAD4;
    u8 fAD8;
    u8 padAD9[3];
    s32 fADC;
    u8 padAE0[0xAE8 - 0xAE0];
    s32 fAE8;
    u8 padAEC[0xC48 - 0xAEC];
    s32 fC48;
    u8 padC4C[4];
    s32 fC50, fC54;
};
struct G { u8 pad[0x38]; f32 f38; };
extern "C" u8 D_00880F30[];
extern "C" u8 D_00880F90[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007A7090[];
extern "C" G* func_002EE8F0();
extern "C" G* func_002EE740();
extern "C" void func_00278A30(S* self, f32 k);
extern "C" void func_001FA130(void* m, const CVector_ENM_NIGH& t, const Qt& r, const CVector_ENM_NIGH& s);
extern "C" void func_00278B20(S* self, V3* v);
extern "C" void func_00278B80(S* self, Q4* q);
extern "C" Mtx func_001F8A30(void* p);
extern "C" CVector_ENM_NIGH func_008D0240(const Mtx& m, void* v);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const void* b);
extern "C" s32 func_00969190(S* self, void* p);
extern "C" Q2 func_001F8AC0(void* axis, s32 a);
extern "C" void func_00278BB0(S* self, const Q2& q);
extern "C" void func_00279180(S* self);
extern "C" void func_00969BA0(S* self);
extern "C" CVector_ENM_NIGH func_009691D0(S* self, s32 a);
extern "C" f32 func_0096A020(S* self, f32 a, f32 b);
extern "C" void func_00967980(S* self) {
    func_00278A30(self, (self->f9E8 ? func_002EE8F0() : func_002EE740())->f38);
    {
        CVector_ENM_NIGH a(&self->v99C);
        func_001FA130(self->m4D0, a, Qt(&self->q9A8), CVector_ENM_NIGH(self->f9D4));
    }
    func_00278B20(self, &self->v99C);
    func_00278B80(self, &self->q9A8);
    func_008D0250(self->mA50, &func_008D0240(func_001F8A30(self->m530), D_00880F30));
    self->fA48 = func_00969190(self, self->mA50);
    func_00278BB0(self, func_001F8AC0(D_00880F90, self->fA48));
    func_00279180(self);
    func_00969BA0(self);
    func_008D0250(self->mA60, &func_009691D0(self, 0));
    func_008D0250(self->mA70, D_007C2DD0);
    func_008D0250(self->mA80, D_007A7090);
    self->fAB0 = 0;
    self->fAB4 = 0;
    self->fAB8 = 0;
    self->fA20 = 0;
    self->fA18 = 0;
    self->fA2C = 0;
    self->fA30 = 0;
    self->fA0C = 0;
    self->fA1C = 0;
    self->fA14 = 0;
    self->fA10 = 0;
    self->fAD8 = 0;
    self->fA24 = 0;
    self->fA40 = 0;
    self->fA44 = 0;
    self->fA28 = 0;
    self->fA3C = 1;
    self->fADC = 0;
    self->fAE8 = self->f9DC;
    self->fAC0 = 0;
    self->fACC = 0.5f;
    self->fAD0 = 1.0f;
    self->fAD4 = func_0096A020(self, self->f9F0, self->f9F4);
    self->fC48 = 0;
    self->fC50 = 0;
    self->fC54 = 0;
}
