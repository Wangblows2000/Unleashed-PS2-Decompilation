#include "common.h"
extern "C" char D_007D5320[];
extern "C" char D_007D4FB0[];
extern "C" char D_007D4FB8[];
extern "C" char D_007D5308[];
extern "C" char D_007D5050[];
extern "C" char D_007D5080[];
extern "C" char D_007D5090[];
extern "C" char D_007D50A0[];
extern "C" char D_007D50B0[];
extern "C" char D_007D50C0[];
extern "C" char D_007D50D0[];
extern "C" char D_007D50E0[];
extern "C" char D_007D50F0[];
extern "C" f32 D_00871AA8;
extern "C" f32 D_008709B0;
extern "C" s32 func_00217440(void* p, void* a, void* b);
extern "C" s32 func_00217530(void* p, void* a, void* b);
extern "C" f32 func_002181F0(void* p, void* a);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_00217920(void* p, void* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00332EB0(void* self);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Cnt { s32 v; void inc() { if (v >= 0) v++; } };
struct S {
    char pad0[0x70];
    s32 m70;
    char pad74[0x80 - 0x74];
    Cnt m80;
    f32 m84;
    char pad88[0x18C - 0x88];
    char m18C[0x18];
    char m1A4[0x10];
};
extern "C" void func_00337240(S* self) {
    if (func_00217440(self->m18C, D_007D5320, D_007D4FB0) && self->m70 == 0 &&
        func_002181F0(self->m18C, D_007D5320) >= D_00871AA8) {
        self->m70 = -1;
        func_002C5C30(0x1C03A9, 0x10, 1, 0);
    }
    if (func_00217530(self->m18C, D_007D5320, D_007D4FB0)) {
        {
            CSDLIB_RCPtr_CSDLIB_CScene a(self->m18C, D_007D5320, D_007D4FB8);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        self->m84 = 60.0f * D_008709B0;
    }
    if (func_00217440(self->m18C, D_007D5320, D_007D4FB8)) {
        if ((self->m84 -= D_008709B0) < 0.0f) {
            self->m84 = 0.0f;
            CSDLIB_RCPtr_CSDLIB_CScene a(self->m18C, D_007D5320, D_007D5308);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
    if (func_00217530(self->m18C, D_007D5320, D_007D5308)) {
        func_00217920(self->m1A4, D_007D5080);
        func_00217920(self->m1A4, D_007D5090);
        func_00217920(self->m1A4, D_007D50A0);
        func_00217920(self->m1A4, D_007D50B0);
        func_00217920(self->m1A4, D_007D5050);
        func_00217920(self->m1A4, D_007D50C0);
        func_00217920(self->m1A4, D_007D50D0);
        func_00217920(self->m1A4, D_007D50E0);
        func_00217920(self->m1A4, D_007D50F0);
        func_00332EB0(self);
        s32* p = &self->m80.v;
        if (self->m80.v >= 0) *p = self->m80.v + 1;
    }
}
