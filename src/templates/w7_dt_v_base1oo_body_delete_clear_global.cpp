// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@) : CD_@A1@ (destructor out of
// line, called with flags 0) with a user body: delete the buffer at +@N1@ (trivial type, no null check) and clear
// the global D_@A2@. Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern void* D_@A2@;
struct W7Pod {
    s32 unk0;
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
#if @N1@ - @N0@ - 4 > 0
    u8 pad0[@N1@ - @N0@ - 4];
#endif
    W7Pod* buf;
};
C_@A0@::~C_@A0@() {
    delete buf;
    D_@A2@ = 0;
}
