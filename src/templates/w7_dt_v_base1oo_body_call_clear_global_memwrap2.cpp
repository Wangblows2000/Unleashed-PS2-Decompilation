// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@) : CD_@A1@ (destructor out of
// line, flags 0) with a user body: func_@A2@(this); D_@A3@ = 0. Member at +@N1@ with two nested inline destructor
// levels whose inner class derives from CD_@A4@ (out of line, flags 0).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
extern void* D_@A3@;
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ { s32 unk0; ~CD_@A4@(); };
#endif
struct W7Inner_@A4@ : CD_@A4@ {
    ~W7Inner_@A4@() {}
};
struct W7Outer_@A4@ {
    W7Inner_@A4@ i;
    ~W7Outer_@A4@() {}
};
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
#if @N1@ - @N0@ - 4 > 0
    u8 pad0[@N1@ - @N0@ - 4];
#endif
    W7Outer_@A4@ m;
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    D_@A3@ = 0;
}
