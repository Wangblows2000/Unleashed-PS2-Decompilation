// Family template (compiled at -O0): MW C++ non-virtual destructor of CD_@SELF@ with a member at +@N0@ of
// polymorphic class C_@A0@ (vtable @A0@, vptr at +@N1@ absolute, inline empty destructor). Deleting path calls
// operator delete. At -O0 MW null-checks the member address before the inline member destructor.
// Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
    u8 unk0[@N1@ - @N0@];
    virtual void unk_v0();
    ~C_@A0@() {}
};
#endif
struct CD_@SELF@ {
    u8 unk0[@N0@];
    C_@A0@ m;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
