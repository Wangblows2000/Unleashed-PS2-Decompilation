// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@) : CD_@A1@ (destructor out of
// line, flags 0) with a user body: if the buffer at +@N2@ is set, delete[] it through an inline helper taking the
// pointer by reference (if (p) { delete[] p; p = 0; }, trivial elements: __dla__FPv) and clear the count at +@N1@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
static inline void W7SafeDeleteArray(u8*& p) {
    if (p) {
        delete[] p;
        p = 0;
    }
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
    s32 n;
#if @N2@ - @N1@ - 4 > 0
    u8 pad1[@N2@ - @N1@ - 4];
#endif
    u8* buf;
};
C_@A0@::~C_@A0@() {
    if (buf) {
        W7SafeDeleteArray(buf);
        n = 0;
    }
}
