// Family template (generated from the parsed destructor shape <n(<n(<v>)>)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
#if (@N2@) - (@N1@) > 0
    u8 pad1[(@N2@) - (@N1@)];
#endif
    virtual ~C_@A0@() {}
};
#endif
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {}
#if (@N1@) - (@N0@) > 0
    u8 pad1[(@N1@) - (@N0@)];
#endif
    C_@A0@ m2;
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    UnkObj1_@SELF@ m3;
};
CD_@SELF@::~CD_@SELF@() {}
