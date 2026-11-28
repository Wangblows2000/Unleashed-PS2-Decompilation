// Family template: func_@A1@(this, func_@A0@(@N0@)); func_@A2@(this, func_@A0@(@N0@)); { C v; func_@A3@(&v,
// this + @N1@); 16-byte q; func_@A4@(&q, this + @N2@); func_@A5@(this, this, &v, &q, this->float@N3@); }
// func_@A6@(this); func_@A7@(this, 2, 0x10003E8); func_@A8@(this + @N4@, this, 4, D_@A9@, 0); then
// this->word@N5@ = this->word@N6@ = this + @N7@. Seed ENM_DAY 0x009317D0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A10@_C3
#define DEF_C_@A10@_C3
struct C_@A10@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A10@() {}
    C_@A10@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A10@(const C_@A10@& o);
    virtual ~C_@A10@() {}
};
#endif
// C_@A10@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
struct W15Q_@SELF@ { f32 v[4]; };
extern "C" void* func_@A0@(s32 id);
extern "C" void func_@A1@(void* s, void* p);
extern "C" void func_@A2@(void* s, void* p);
extern "C" void func_@A3@(C_@A10@* v, void* p);
extern "C" void func_@A4@(W15Q_@SELF@* q, void* p);
extern "C" void func_@A5@(void* s, void* t, C_@A10@* v, W15Q_@SELF@* q, f32 f);
extern "C" void func_@A6@(void* s);
extern "C" void func_@A7@(void* s, s32 a, s32 b);
extern "C" void func_@A8@(void* a, void* s, s32 n, void* d, s32 f);
extern "C" u8 D_@A9@[];
extern "C" void func_@SELF@(u8* s) {
    func_@A1@(s, func_@A0@(@N0@));
    func_@A2@(s, func_@A0@(@N0@));
    {
        C_@A10@ v;
        func_@A3@(&v, s + @N1@);
        W15Q_@SELF@ q;
        func_@A4@(&q, s + @N2@);
        func_@A5@(s, s, &v, &q, *(f32*)(s + @N3@));
    }
    func_@A6@(s);
    func_@A7@(s, 2, 0x10003E8);
    func_@A8@(s + @N4@, s, 4, D_@A9@, 0);
    *(u8**)(s + @N5@) = s + @N7@;
    *(u8**)(s + @N6@) = s + @N7@;
}
