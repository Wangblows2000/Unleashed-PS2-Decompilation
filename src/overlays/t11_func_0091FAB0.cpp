#include "common.h"
struct C_008621F8 {
    f32 x; f32 y; f32 z;
    C_008621F8(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_008621F8() {}
};
struct V4_T11 { f32 x; f32 y; f32 z; f32 w; V4_T11() {} };
struct Q_T11 { u8 b[0x40]; };
struct O_0091FAB0 { u8 u0[0xCA0]; C_008621F8 uo; };
extern "C" V4_T11 func_001F90B0(const C_008621F8&, const C_008621F8&, const C_008621F8&);
extern "C" Q_T11 func_001FA1B0(const V4_T11&);
extern "C" C_008621F8 func_001FA620(const Q_T11&, const C_008621F8&);
extern "C" C_008621F8 func_0091FAB0(O_0091FAB0* s, const C_008621F8& x, const C_008621F8& y) {
    V4_T11 r1 = func_001F90B0(C_008621F8(0.0f, 0.0f, -1.0f), s->uo, C_008621F8(0.0f, 1.0f, 0.0f));
    V4_T11 r2 = func_001F90B0(C_008621F8(0.0f, 1.0f, 0.0f), y, s->uo);
    C_008621F8 t = func_001FA620(func_001FA1B0(r1), x);
    return func_001FA620(func_001FA1B0(r2), t);
}
