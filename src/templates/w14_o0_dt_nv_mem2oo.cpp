// Family template (compiled at -O0): MW C++ non-virtual destructor of CD_@SELF@ with two members of class CD_@A0@
// (destructor out of line, called with -1) at +@N0@ and +@N1@, no body. Deleting path calls operator delete.
// Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    u8 unk0[@N1@ - @N0@];
    ~CD_@A0@();
};
#endif
struct CD_@SELF@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    CD_@A0@ m0;
    CD_@A0@ m1;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
