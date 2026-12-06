#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_LANCER() {}
};
struct V4_T17 { f32 x; f32 y; f32 z; f32 w; };
struct Q_T17 { u8 b[0x40]; };
template <class T> static inline T* addr_t17(const T& r) { return (T*)&r; }
struct U_00987EC0 { u8 u0[0x30]; Q_T17 q30; };
struct O_00987EC0 { u8 u0[0x994]; U_00987EC0* u994; };
extern "C" CVector_LANCER func_001F93C0(const Q_T17*);
extern "C" V4_T17 func_001F90B0(const CVector_LANCER&, const CVector_LANCER&, const CVector_LANCER&);
extern "C" Q_T17 func_001FA1B0(const V4_T17&);
extern "C" void func_001FA620(Q_T17*, Q_T17*, s32);
extern "C" s32 func_00987EC0(Q_T17* out, O_00987EC0* s, s32 x) {
    const CVector_LANCER& p = func_001F93C0(&s->u994->q30);
    const V4_T17& r = func_001F90B0(p, CVector_LANCER(0.0f, 0.0f, 1.0f), CVector_LANCER(0.0f, 1.0f, 0.0f));
    func_001FA620(out, addr_t17(func_001FA1B0(r)), x);
    return 0;
}
