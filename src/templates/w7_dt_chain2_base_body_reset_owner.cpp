// Family template: MW C++ virtual destructor of C_@A0@ : C_@A1@ (vptr at +0). The inline base destructor has a
// body: if the pointer at +@N0@ is set, store 0x01000001 to its word at +@N1@ and clear its word at +@N2@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct W7Target {
    s32 w[64];
};
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    virtual ~C_@A1@() {
        if (t) {
            t->w[@N1@ / 4] = 0x01000001;
            t->w[@N2@ / 4] = 0;
        }
    }
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    W7Target* t;
};
#endif
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
