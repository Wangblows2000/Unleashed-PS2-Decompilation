#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Q4 { f32 a, b, c, d; };
struct M16 { f32 m[16]; };
struct S {
    char pad0[0xC4]; s32 fC4;
    char pad1[0x99C - 0xC8]; char m99C[0x9A8 - 0x99C]; char m9A8[4];
    char pad2[0x9E8 - 0x9AC]; s32 f9E8;
    char pad3[0xA0C - 0x9EC]; s32 fA0C;
    char pad4[0xA20 - 0xA10]; s32 fA20;
    char pad5[0xA2C - 0xA24]; s32 fA2C;
    char pad6[0xA40 - 0xA30]; s32 fA40;
    char pad7[0xA48 - 0xA44]; s32 fA48;
    char pad8[4]; f32 fA50; f32 fA54; f32 fA58;
    char pad9[0xAD8 - 0xA5C]; u8 bAD8;
};
struct G { char pad[0x38]; f32 f38; };
extern "C" {
extern u8 D_00880F90[];
extern u8 D_00880F30[];
void func_00969A90(S* s, s32 a);
void func_009695F0(S* s, s32 a);
void func_00278B20(S* s, void* p);
void func_00278B80(S* s, void* p);
void func_00278BB0(S* s, const Q4& q);
void func_00279180(S* s);
void func_00278A30(S* s, f32 f);
f32 func_0067B4B8(f32 a, f32 b);
G* func_002EE740();
G* func_002EE8F0();
}
extern "C" Q4 func_001F8AC0(void* g, s32 i);
extern "C" M16 func_001F8A30(void* a);
extern "C" CVector_ENM_NIGH func_008D0240(const M16& a, void* g);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_00969EE0(S* self) {
    self->fA20 = 0;
    self->fA2C = 0;
    func_00969A90(self, 0);
    self->fA0C = 1;
    func_00278B20(self, self->m99C);
    func_00278B80(self, self->m9A8);
    func_008D0250(&self->fA50, func_008D0240(func_001F8A30((char*)self + 0x530), D_00880F30));
    self->fA48 = (s32)(10430.378f * func_0067B4B8(-self->fA58, self->fA50)) + 0x4000;
    func_00278BB0(self, func_001F8AC0(D_00880F90, self->fA48));
    func_00279180(self);
    if (self->fC4) self->bAD8 = 1;
    self->fA40 = 0;
    func_009695F0(self, 0);
    if (!self->f9E8) func_00278A30(self, func_002EE740()->f38);
    else func_00278A30(self, func_002EE8F0()->f38);
}
