#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() {}
    virtual ~CVector_LANCER() {}
};
struct W_00992AE0 { u8 b[16]; };
struct G_00992AE0 { u8 p[0xD0]; CVector_LANCER uD0; };
struct H_00992AE0 { u8 p[0x520]; CVector_LANCER u520; };
struct M_00992AE0 { u8 p[0x6F8]; void* u6F8; };
struct S_00992AE0 { s32 u0; H_00992AE0* u4; s32 w8; u8 pC[4]; CVector_LANCER u10; CVector_LANCER u20; CVector_LANCER u30; };
extern "C" M_00992AE0* D_00872CE8;
extern "C" G_00992AE0* D_00872F48;
extern "C" s32 func_00298E30(void*, s32);
extern "C" CVector_LANCER func_00985EE0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void func_001F97A0(W_00992AE0*, const CVector_LANCER*);
extern "C" void func_00298CE0(void*, s32, W_00992AE0*, W_00992AE0*, W_00992AE0*, f32);
extern "C" void func_00992AE0(S_00992AE0* s) {
    if (s->w8 == -1) return;
    void* o = D_00872CE8->u6F8;
    if (!o) return;
    if (!func_00298E30(o, s->w8)) return;
    if (s->u0) {
        func_00985EE0(s->u30, D_00872F48->uD0);
    } else if (s->u4) {
        func_00985EE0(s->u30, s->u4->u520);
    }
    W_00992AE0 c, b, a;
    func_001F97A0(&a, &s->u30);
    func_001F97A0(&b, &s->u20);
    func_001F97A0(&c, &s->u10);
    func_00298CE0(o, s->w8, &c, &b, &a, -1.0f);
}
