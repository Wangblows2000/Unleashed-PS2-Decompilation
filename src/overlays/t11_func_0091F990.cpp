#include "common.h"
struct CVector_ENM_DAY {
    f32 x; f32 y; f32 z;
    CVector_ENM_DAY(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_ENM_DAY() {}
};
struct V4_T11 { f32 x; f32 y; f32 z; f32 w; V4_T11() {} };
struct Q_T11 { u8 b[0x40]; };
struct O_0091F990 { u8 u0[0xCA0]; CVector_ENM_DAY uo; };
extern "C" V4_T11 func_001F90B0(const CVector_ENM_DAY&, const CVector_ENM_DAY&, const CVector_ENM_DAY&);
extern "C" Q_T11 func_001FA1B0(const V4_T11&);
extern "C" CVector_ENM_DAY func_001FA620(const Q_T11&, const CVector_ENM_DAY&);
extern "C" CVector_ENM_DAY func_0091F990(O_0091F990* s, const CVector_ENM_DAY& x, const CVector_ENM_DAY& y) {
    V4_T11 r1 = func_001F90B0(s->uo, CVector_ENM_DAY(0.0f, 0.0f, -1.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    V4_T11 r2 = func_001F90B0(y, CVector_ENM_DAY(0.0f, 1.0f, 0.0f), s->uo);
    CVector_ENM_DAY t = func_001FA620(func_001FA1B0(r2), x);
    return func_001FA620(func_001FA1B0(r1), t);
}
