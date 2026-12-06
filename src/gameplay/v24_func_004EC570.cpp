#include "common.h"
extern "C" const s32 D_00814378[], D_00814390[], D_008143A8[], D_008143C0[];
extern "C" const s32 D_008143D8[], D_008143F0[], D_00814408[];
extern "C" const s32 D_008144A0[];
extern "C" s32 D_0087C324[], D_0087C328[];
extern "C" char D_00814920[], D_00814928[], D_00814938[];
class C { public: void func_004EC910(); };
typedef void (C::*PM)();
extern "C" void* func_00364F90();
extern "C" u16 func_00368AF0(void* p, s32 a);
extern "C" void func_002C5C30(int id, int a, int b, int c);
extern "C" void func_00217920(s32 a, s32 b);
extern "C" void func_00219030(s32 a, s32 b, f32 x, f32 y);
extern "C" void func_00218A70(s32 a, s32 b, char* s, s32 c);
extern "C" void func_002194A0(void* d, s32 a, s32 b, void* s, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" s32 func_0053A0B0(void* p);
struct Bs { Bs(const s32& a, const s32& b) { func_002194A0(this, a, b, D_00814920, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(const s32& a, const s32& b) : Bs(a, b) {} virtual void v0(); char pad[0x4]; };
static inline void H(const s32& a, const s32& b) {
    func_00217920(a, b);
    func_00219030(a, b, (f32)(D_0087C324[0] / 2), (f32)(D_0087C328[0] / 2));
    CSDLIB_RCPtr_CSDLIB_CScene o(a, b);
    CSDLIB_RCPtrAbs_Construct2(&o, 0);
}
struct E { s32 n0; char p4[0x20]; u8 b24; u8 b25; char p26[2]; s32 n28; s32 n2C; };
struct X { s32 n0; char p4[0x20]; s32 n24; char p28[8]; };
struct Self {
    char pad0[8];
    s32 n8;
    char padC[0x3B0 - 0xC];
    X x;
    E e[3];
    char pad470[0x478 - 0x470];
    s32 n478;
    char pad47C[0x674 - 0x47C];
    s32 n674;
    s32 n678;
    char pad67C[0x7B8 - 0x67C];
    PM pm;
};
extern "C" void func_004EC570(Self* self) {
    self->x.n0 = D_00814378[0];
    self->e[0].n0 = D_00814390[0];
    self->e[0].n28 = D_008143D8[0];
    self->e[1].n0 = D_008143A8[0];
    self->e[1].n28 = D_008143F0[0];
    self->e[2].n0 = D_008143C0[0];
    self->e[2].n28 = D_00814408[0];
    u16 f = func_00368AF0(func_00364F90(), self->n478);
    if (f & 1) self->e[0].b24 = 1;
    if (f & 2) self->e[1].b24 = 1;
    if (f & 4) self->e[2].b24 = 1;
    if (f & 8) self->e[0].b25 = 1;
    if (f & 0x10) self->e[1].b25 = 1;
    if (f & 0x20) self->e[2].b25 = 1;
    func_002C5C30(D_008144A0[0], 0, 0, 0);
    X* x = &self->x;
    H(x->n24, x->n0);
    for (s32 i = 0; i < 3; i++) {
        E* e = &self->e[i];
        func_00218A70(e->n2C, e->n0, D_00814928, self->n478);
        func_00218A70(e->n2C, e->n0, D_00814938, self->n478);
        H(e->n2C, e->n0);
        if (e->b25) H(e->n2C, e->n28);
    }
    self->n678 = 3;
    self->n674 = 0;
    self->n8 = -1;
    self->pm = &C::func_004EC910;
    if (func_0053A0B0(&self->pm)) (((C*)self)->*self->pm)();
}
