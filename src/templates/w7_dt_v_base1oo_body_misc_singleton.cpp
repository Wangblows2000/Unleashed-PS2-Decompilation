// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) : CD_@A1@ (destructor out of line,
// flags 0) with a user body: func_@A2@(this); func_@A3@(1); if (D_@A4@ == this) D_@A4@ = 0; D_@A5@ = 1.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct C_@A0@;
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(s32 n);
extern C_@A0@* D_@A4@;
extern s32 D_@A5@;
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    func_@A3@(1);
    if (D_@A4@ == this) D_@A4@ = 0;
    D_@A5@ = 1;
}
