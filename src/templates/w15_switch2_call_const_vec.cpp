// Family template: switch (u8 k) { case 0: func_@A0@(this, x, D_@A2@); break; case 1: func_@A1@(this, x, D_@A2@); }
// with D_@A2@ a constant C vector. Seed ENM_DAY 0x009324D0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_008621F8
#define DEF_C_008621F8
struct C_008621F8 {
    f32 x;
    f32 y;
    f32 z;
    C_008621F8(const C_008621F8& o);
    virtual ~C_008621F8() {}
};
#endif
extern "C" const C_008621F8 D_@A2@;
extern "C" void func_@A0@(void* s, void* x, const C_008621F8& v);
extern "C" void func_@A1@(void* s, void* x, const C_008621F8& v);
extern "C" void func_@SELF@(void* s, u8 k, void* x) {
    switch (k) {
    case 0:
        func_@A0@(s, x, D_@A2@);
        break;
    case 1:
        func_@A1@(s, x, D_@A2@);
        break;
    }
}
