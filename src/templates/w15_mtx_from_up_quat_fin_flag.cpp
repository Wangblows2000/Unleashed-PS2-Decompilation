// Family template: q = func_@A0@(C_@A4@(0, 1, 0)) into a 16-byte local; m = identity (func_001FA0A0);
// func_@A1@(&m, &q); func_@A2@(&m, x); func_@A3@(this); sets bit 0 of the u16 flags at +@N0@.
// Seed ENM_DAY 0x009383C0. Names UNKNOWN.
// C_@A4@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A4@_C3
#define DEF_C_@A4@_C3
struct C_@A4@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A4@() {}
    C_@A4@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A4@(const C_@A4@& o);
    virtual ~C_@A4@() {}
};
#endif
struct W15Q_@SELF@ { f32 v[4]; };
struct W15M_@SELF@ { f32 m[16]; };
extern "C" void func_@A0@(W15Q_@SELF@* q, const C_@A4@& axis);
extern "C" void func_001FA0A0(W15M_@SELF@* m);
extern "C" void func_@A1@(W15M_@SELF@* m, W15Q_@SELF@* q);
extern "C" void func_@A2@(W15M_@SELF@* m, void* x);
extern "C" void func_@A3@(void* s);
extern "C" void func_@SELF@(u8* s, void* x) {
    W15Q_@SELF@ q;
    func_@A0@(&q, C_@A4@(0.0f, 1.0f, 0.0f));
    W15M_@SELF@ m;
    func_001FA0A0(&m);
    func_@A1@(&m, &q);
    func_@A2@(&m, x);
    func_@A3@(s);
    *(u16*)(s + @N0@) |= 1;
}
