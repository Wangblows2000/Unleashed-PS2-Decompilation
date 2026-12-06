#include "common.h"
extern "C" char D_00814450[];
class C { public: void func_004ECCD0(); };
typedef void (C::*PM)();
extern "C" void func_002194A0(void* d, s32 a, s32 b, void* s, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(const s32& a, const s32& b) { func_002194A0(this, a, b, D_00814450, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(const s32& a, const s32& b) : Bs(a, b) {} virtual void v0(); char pad[0x4]; };
static inline void H(const s32& a, const s32& b) {
    CSDLIB_RCPtr_CSDLIB_CScene o(a, b);
    CSDLIB_RCPtrAbs_Construct2(&o, 0);
}
struct E { s32 n0; char p4[0x20]; u8 b24; u8 b25; char p26[2]; s32 n28; s32 n2C; };
struct X { s32 n0; char p4[0x20]; s32 n24; char p28[8]; };
struct Self {
    char pad0[0x3B0];
    X x;
    E e[3];
    char pad470[0x674 - 0x470];
    f32 f674;
    s32 n678;
    char pad67C[0x7B8 - 0x67C];
    PM pm;
};
extern "C" void func_004ECBA0(Self* self) {
    for (s32 i = 0; i < 3; i++) {
        E* e = &self->e[i];
        e->b24 = 0;
        e->b25 = 0;
        H(e->n2C, e->n0);
        H(e->n2C, e->n28);
    }
    X* x = &self->x;
    H(x->n24, x->n0);
    self->n678 = 4;
    self->f674 = 16.0f;
    self->pm = &C::func_004ECCD0;
}
