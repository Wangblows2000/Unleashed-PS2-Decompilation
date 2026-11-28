// Family template: func_@A0@(this, 2, 0x10003E8); { C_@A8@ v; func_@A1@(&v, this + @N0@); 16-byte q;
// func_@A2@(&q, this + @N1@); func_@A3@(this, this, &v, &q, this->float@N2@); } then func_@A4@..func_@A7@(this).
// Seed ENM_DAY 0x008EB6E0. Names UNKNOWN.
// C_@A8@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A8@_C3
#define DEF_C_@A8@_C3
struct C_@A8@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A8@() {}
    C_@A8@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A8@(const C_@A8@& o);
    virtual ~C_@A8@() {}
};
#endif
struct W15Q_@SELF@ { f32 v[4]; };
extern "C" void func_@A0@(void* s, s32 a, s32 b);
extern "C" void func_@A1@(C_@A8@* v, void* p);
extern "C" void func_@A2@(W15Q_@SELF@* q, void* p);
extern "C" void func_@A3@(void* s, void* t, C_@A8@* v, W15Q_@SELF@* q, f32 f);
extern "C" void func_@A4@(void* s);
extern "C" void func_@A5@(void* s);
extern "C" void func_@A6@(void* s);
extern "C" void func_@A7@(void* s);
extern "C" void func_@SELF@(u8* s) {
    func_@A0@(s, 2, 0x10003E8);
    {
        C_@A8@ v;
        func_@A1@(&v, s + @N0@);
        W15Q_@SELF@ q;
        func_@A2@(&q, s + @N1@);
        func_@A3@(s, s, &v, &q, *(f32*)(s + @N2@));
    }
    func_@A4@(s);
    func_@A5@(s);
    func_@A6@(s);
    func_@A7@(s);
}
