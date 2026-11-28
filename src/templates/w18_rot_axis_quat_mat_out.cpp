// Family template: V4 q = func_@A1@(*(C_@A0@*)(self+@N0@), C_@A0@(0,0,1), C_@A0@(0,1,0)) (axis/angle -> quaternion);
// func_@A3@(out, &func_@A2@(q) (quaternion -> 64-byte matrix), x). C_@A0@ is a 12-byte vector class with virtual
// destructor. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_RAQ_@A0@
#define DEF_W18_RAQ_@A0@
struct C_@A0@ {
    f32 x; f32 y; f32 z;
    C_@A0@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_@A0@() {}
};
#endif
#ifndef DEF_W18_RAQ_COMMON
#define DEF_W18_RAQ_COMMON
struct V4_W18Q { f32 x; f32 y; f32 z; f32 w; };
struct Q_W18Q { u8 b[0x40]; };
template <class T> static inline T* addr_w18q(const T& r) { return (T*)&r; }
#endif
struct O_@SELF@ { u8 u0[@N0@]; C_@A0@ uo; };
extern "C" V4_W18Q func_@A1@(const C_@A0@&, const C_@A0@&, const C_@A0@&);
extern "C" Q_W18Q func_@A2@(const V4_W18Q&);
extern "C" void func_@A3@(Q_W18Q*, Q_W18Q*, s32);
extern "C" void func_@SELF@(Q_W18Q* out, O_@SELF@* s, s32 x) {
    const V4_W18Q& r = func_@A1@(s->uo, C_@A0@(0.0f, 0.0f, 1.0f), C_@A0@(0.0f, 1.0f, 0.0f));
    func_@A3@(out, addr_w18q(func_@A2@(r)), x);
}
