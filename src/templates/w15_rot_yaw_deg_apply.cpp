// Family template: q = copy of the 4-float rotation at +@N0@ (fields @N0@..@N3@); q is multiplied (func_@A1@(&q, r)) by
// r = func_@A0@(C_@A3@(0, 1, 0), (s32)(182.0444336f * deg)) (axis-angle, 65536 units per turn);
// func_@A2@(this, &q). Seed ENM_DAY 0x008D0DB0. Names UNKNOWN.
// C_@A3@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A3@_C3
#define DEF_C_@A3@_C3
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A3@() {}
    C_@A3@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A3@(const C_@A3@& o) { func_001F9760(o); }
    void func_001F9760(const C_@A3@& o);
    virtual ~C_@A3@() {}
};
#endif
struct W15Q_@SELF@ { f32 x, y, z, w; };
extern "C" W15Q_@SELF@ func_@A0@(const C_@A3@& axis, s32 angle);
extern "C" void func_@A1@(W15Q_@SELF@* a, const W15Q_@SELF@& b);
extern "C" void func_@A2@(void* s, W15Q_@SELF@* q);
extern "C" void func_@SELF@(u8* s, f32 deg) {
    W15Q_@SELF@ q;
    q.x = *(f32*)(s + @N0@);
    q.y = *(f32*)(s + @N1@);
    q.z = *(f32*)(s + @N2@);
    q.w = *(f32*)(s + @N3@);
    func_@A1@(&q, func_@A0@(C_@A3@(0.0f, 1.0f, 0.0f), (s32)(182.0444336f * deg)));
    func_@A2@(s, &q);
}
