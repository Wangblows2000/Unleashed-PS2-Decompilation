#include "common.h"
struct C_008621F8 {
    f32 x; f32 y; f32 z;
    C_008621F8(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_008621F8() {}
};
struct V4_T11 { f32 x; f32 y; f32 z; f32 w; };
struct Q_T11 { u8 b[0x40]; };
template <class T> static inline T* addr_t11(const T& r) { return (T*)&r; }
struct O_00911040 { u8 u0[0xB00]; C_008621F8 uo; };
extern "C" V4_T11 func_001F90B0(const C_008621F8&, const C_008621F8&, const C_008621F8&);
extern "C" Q_T11 func_001FA1B0(const V4_T11&);
extern "C" void func_001FA620(Q_T11*, Q_T11*, s32);
extern "C" void func_00911040(Q_T11* out, O_00911040* s, s32 x) {
    const V4_T11& r = func_001F90B0(C_008621F8(0.0f, 0.0f, -1.0f), s->uo, C_008621F8(0.0f, 1.0f, 0.0f));
    func_001FA620(out, addr_t11(func_001FA1B0(r)), x);
}
