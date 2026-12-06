#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_LANCER() {}
};
struct P_0098A5B0 { f32 ax; f32 ay; f32 az; f32 bx; f32 by; f32 bz; s32 type; f32 f; };
struct O_0098A5B0 { u8 u0[0x11E0]; u8 u11E0[0x10]; CVector_LANCER u11F0; };
extern "C" void func_009929B0(void*, const CVector_LANCER&, const CVector_LANCER&);
extern "C" CVector_LANCER func_00985EE0(const CVector_LANCER&, const CVector_LANCER&);
inline void assign_0098A5B0(CVector_LANCER& d, const CVector_LANCER& v) { func_00985EE0(d, v); }
extern "C" void func_00992BD0(void*, f32);
extern "C" void func_00992890(void*, const CVector_LANCER&, const CVector_LANCER&, const CVector_LANCER&);
extern "C" s32 func_0098A5B0(O_0098A5B0* s, P_0098A5B0 p) {
    if (p.type == 0) {
        func_009929B0(s->u11E0, CVector_LANCER(p.ax, p.ay, p.az), CVector_LANCER(0.0f, 1.0f, 0.0f));
    } else if (p.type == 1) {
        assign_0098A5B0(s->u11F0, CVector_LANCER(p.ax, p.ay, p.az));
    } else if (p.type == 2) {
        func_00992BD0(s->u11E0, p.f);
    } else if (p.type == 3) {
        func_00992890(s->u11E0, CVector_LANCER(p.ax, p.ay, p.az), CVector_LANCER(0.0f, 1.0f, 0.0f), CVector_LANCER(p.bx, p.by, p.bz));
    }
    return 1;
}
