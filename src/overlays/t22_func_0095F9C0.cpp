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
    char pad2[0x9EC - 0x9AC]; s32 f9EC;
    char pad3[0xA20 - 0x9F0]; s32 fA20;
    char pad4[0xA34 - 0xA24]; s32 fA34;
    char pad5[0xA48 - 0xA38]; s32 fA48;
    char pad6[0xA68 - 0xA4C]; s32 fA68; s32 fA6C;
    f32 fA70; f32 fA74; f32 fA78;
    char pad7[0xB20 - 0xA7C]; u8 bB20;
};
struct G { char pad[0x34]; f32 f34; };
extern "C" {
extern u8 D_00880F90[];
extern u8 D_00880F30[];
void func_0095F5D0(S* s, s32 a);
void func_00278B20(S* s, void* p);
void func_00278B80(S* s, void* p);
void func_00278BB0(S* s, const Q4& q);
void func_00279180(S* s);
void func_00278A30(S* s, f32 f);
f32 func_0067B4B8(f32 a, f32 b);
G* func_002EE590();
G* func_002EE3E0();
}
extern "C" Q4 func_001F8AC0(void* g, s32 i);
extern "C" M16 func_001F8A30(void* a);
extern "C" CVector_ENM_NIGH func_008D0240(const M16& a, void* g);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_0095F9C0(S* self) {
    self->fA34 = 0;
    self->fA48 = 0;
    self->fA68 = 0;
    func_0095F5D0(self, 0);
    self->fA20 = 1;
    func_00278B20(self, self->m99C);
    func_00278B80(self, self->m9A8);
    func_008D0250(&self->fA70, func_008D0240(func_001F8A30((char*)self + 0x530), D_00880F30));
    self->fA6C = (s32)(10430.378f * func_0067B4B8(-self->fA78, self->fA70)) + 0x4000;
    func_00278BB0(self, func_001F8AC0(D_00880F90, self->fA6C));
    func_00279180(self);
    if (self->fC4) self->bB20 = 1;
    f32 f;
    if (self->f9EC) f = func_002EE590()->f34;
    else f = func_002EE3E0()->f34;
    func_00278A30(self, f);
}
