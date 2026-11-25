// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@) : CD_@A1@ (destructor out of
// line, flags 0) with a member array at +@N1@ of @N3@ elements of @N2@ bytes whose destructor CD_@A2@ is out of line
// (destroyed with __destroy_arr). Deleting path calls operator delete (__dl__FPv). Placeholder class names.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    u8 d[@N2@];
    ~CD_@A2@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
#if @N1@ - @N0@ - 4 > 0
    u8 pad0[@N1@ - @N0@ - 4];
#endif
    CD_@A2@ a[@N3@];
};
C_@A0@::~C_@A0@() {}
