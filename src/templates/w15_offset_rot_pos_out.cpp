// Family template: q = 4-float rotation at +@N0@..@N3@; r = func_@A0@(this->word@N4@) (vector by value);
// off = C(0, 0.2f, 2.4f); func_@A3@(&off, func_@A2@(func_@A1@(q), off)) (rotated offset, result discarded);
// func_@A4@(&r, off); func_@A3@(dst, r) (result discarded). Seed ENM_DAY 0x008D5D00. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A5@_C3
#define DEF_C_@A5@_C3
struct C_@A5@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A5@() {}
    C_@A5@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A5@(const C_@A5@& o);
    virtual ~C_@A5@() {}
};
#endif
// C_@A5@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
struct W15Q_@SELF@ { f32 x, y, z, w; };
struct W15M_@SELF@ { f32 m[16]; };
extern "C" C_@A5@ func_@A0@(s32 id);
extern "C" W15M_@SELF@ func_@A1@(const W15Q_@SELF@& q);
extern "C" C_@A5@ func_@A2@(const W15M_@SELF@& m, const C_@A5@& v);
extern "C" C_@A5@ func_@A3@(void* dst, const C_@A5@& v);
extern "C" void func_@A4@(C_@A5@* a, const C_@A5@& b);
extern "C" void func_@SELF@(u8* s, void* dst) {
    W15Q_@SELF@ q;
    q.x = *(f32*)(s + @N0@);
    q.y = *(f32*)(s + @N1@);
    q.z = *(f32*)(s + @N2@);
    q.w = *(f32*)(s + @N3@);
    C_@A5@ r = func_@A0@(*(s32*)(s + @N4@));
    C_@A5@ off(0.0f, 0.2f, 2.4f);
    func_@A3@(&off, func_@A2@(func_@A1@(q), off));
    func_@A4@(&r, off);
    func_@A3@(dst, r);
}
