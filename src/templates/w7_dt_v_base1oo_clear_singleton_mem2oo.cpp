// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) : CD_@A1@ (destructor out of line,
// flags 0) with a user body that clears the global instance pointer D_@A2@ when it points to this object, and
// two members with out-of-line destructors (flags -1): CD_@A3@ at +@N0@ and CD_@A4@ at +@N1@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct C_@A0@;
extern C_@A0@* D_@A2@;
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ { s32 unk0; ~CD_@A3@(); };
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ { s32 unk0; ~CD_@A4@(); };
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    u8 pad0[@N0@ - 4];
    CD_@A3@ a;
    u8 pad1[@N1@ - @N0@ - 4];
    CD_@A4@ b;
};
C_@A0@::~C_@A0@() {
    if (D_@A2@ == this) D_@A2@ = 0;
}
