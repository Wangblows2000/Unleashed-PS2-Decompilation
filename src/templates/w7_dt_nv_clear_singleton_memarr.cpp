// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that clears the global instance
// pointer D_@A0@ when it points to this object, and a member array at +@N0@ of @N2@ elements of @N1@ bytes
// (out-of-line destructor CD_@A1@, destroyed with __destroy_arr). Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct CD_@SELF@;
extern CD_@SELF@* D_@A0@;
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 d[@N1@];
    ~CD_@A1@();
};
#endif
struct CD_@SELF@ {
    u8 pad0[@N0@];
    CD_@A1@ a[@N2@];
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (D_@A0@ == this) D_@A0@ = 0;
}
