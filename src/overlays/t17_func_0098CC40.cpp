#include "common.h"
struct CVector_LANCER;
extern "C" void func_001F9760(CVector_LANCER*, const CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
typedef CVector_LANCER V_t17;
struct Q_0098CC40 { u8 b[0x40]; };
struct V4_0098CC40 { f32 x; f32 y; f32 z; f32 w; };
struct P_0098CC40 { u8 u0[0x10]; V_t17 u10; u8 p0[0x74 - 0x20]; f32 u74; };
struct T_0098CC40 { u8 u0[0x5C]; P_0098CC40* u5C; u8 p0[0xF8 - 0x60]; f32 uF8; u8 p1[0x100 - 0xFC]; V_t17 u100; V_t17 u110; };
struct U_0098CC40 { u8 u0[0x520]; V_t17 u520; u8 p0[0x110C - 0x530]; f32 u110C; };
extern "C" U_0098CC40* func_00164070(T_0098CC40*);
extern "C" V_t17 func_00985EE0(const V_t17&, const V_t17&);
extern "C" V_t17 func_009865E0(const V_t17&, const V_t17&);
extern "C" V_t17 func_009865D0(const V_t17&, f32);
extern "C" V_t17 func_009865F0(const V_t17&, const V_t17&);
extern "C" f32 func_001F9300(V_t17*, const V_t17&);
extern "C" void func_00278B40(U_0098CC40*, const V_t17&);
extern "C" Q_0098CC40 func_00987E20(U_0098CC40*, V_t17, V_t17);
extern "C" void func_001F9F50(Q_0098CC40*, s32);
extern "C" V4_0098CC40 func_001F8B90(const Q_0098CC40&);
extern "C" void func_00278BB0(U_0098CC40*, const V4_0098CC40&);
extern "C" void func_0098CC40(T_0098CC40* t) {
    U_0098CC40* u = func_00164070(t);
    V_t17 p(t->u5C->u10);
    if (t->uF8 > t->u5C->u74) {
        f32 len = func_001F9300(&t->u110, func_009865E0(t->u5C->u10, t->u100));
        func_00985EE0(p, func_009865F0(t->u100, func_009865D0(t->u110, len)));
    }
    func_00278B40(u, p);
    const Q_0098CC40& q = func_00987E20(u, u->u520, t->u110);
    func_001F9F50((Q_0098CC40*)&q, (s32)(182.04444885253906f * u->u110C));
    func_00278BB0(u, func_001F8B90(q));
}
