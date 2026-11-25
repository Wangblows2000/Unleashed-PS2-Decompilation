// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@) : CD_@A1@ (destructor out of
// line, flags 0) with a user body: if the buffer at +@N1@ is set, delete[] it (__dla__FPv) and clear it; if the
// array at +@N2@ is set, free it through an inline helper with its own null check (operator delete[] on p - 16,
// the array cookie) and clear it. Deleting path calls operator delete (__dl__FPv). Placeholder class names.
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
    u8* buf;
#if @N2@ - @N1@ - 4 > 0
    u8 pad1[@N2@ - @N1@ - 4];
#endif
    void* arr;
};
C_@A0@::~C_@A0@() {
    if (buf) {
        delete[] buf;
        buf = 0;
    }
    if (arr) {
        W7FreeCookie(arr);
        arr = 0;
    }
}
