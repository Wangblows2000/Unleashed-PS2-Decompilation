// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@) : CD_@A1@ (destructor out of
// line, flags 0) with a user body that frees two cookie arrays (at +@N1@ and +@N2@): if set, free through an inline
// helper with its own null check (operator delete[] on p - 16) and clear. Deleting path: __dl__FPv.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
void operator delete[](void* p);
static inline void W7FreeCookie(void* q) {
    if (q) operator delete[]((char*)q - 16);
}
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
    void* a;
#if @N2@ - @N1@ - 4 > 0
    u8 pad1[@N2@ - @N1@ - 4];
#endif
    void* b;
};
C_@A0@::~C_@A0@() {
    if (a) {
        W7FreeCookie(a);
        a = 0;
    }
    if (b) {
        W7FreeCookie(b);
        b = 0;
    }
}
