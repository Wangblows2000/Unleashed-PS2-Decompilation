#include "common.h"
struct CVector_ENM_DAY {
    f32 x; f32 y; f32 z;
    CVector_ENM_DAY(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_ENM_DAY() {}
};
struct V4_T11 { f32 x; f32 y; f32 z; f32 w; };
struct Q_T11 { u8 b[0x40]; };
template <class T> static inline T* addr_t11(const T& r) { return (T*)&r; }
struct O_00910FA0 { u8 u0[0xB00]; CVector_ENM_DAY uo; };
extern "C" V4_T11 func_001F90B0(const CVector_ENM_DAY&, const CVector_ENM_DAY&, const CVector_ENM_DAY&);
extern "C" Q_T11 func_001FA1B0(const V4_T11&);
extern "C" void func_001FA620(Q_T11*, Q_T11*, s32);
extern "C" void func_00910FA0(Q_T11* out, O_00910FA0* s, s32 x) {
    const V4_T11& r = func_001F90B0(s->uo, CVector_ENM_DAY(0.0f, 0.0f, -1.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    func_001FA620(out, addr_t11(func_001FA1B0(r)), x);
}
