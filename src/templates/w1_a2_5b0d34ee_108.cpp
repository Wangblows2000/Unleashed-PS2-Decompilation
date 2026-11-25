// Family template (generated from the parsed destructor shape <n(<v+B>)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if (@N0@) - (@N0@) > 0
    u8 unk0[(@N0@) - (@N0@)];
#endif
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : CD_@A1@ {
#if (@N0@) - (@N0@ + 4) > 0
    u8 pad1[(@N0@) - (@N0@ + 4)];
#endif
    virtual ~C_@A0@() {}
};
#endif
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    C_@A0@ m1;
};
CD_@SELF@::~CD_@SELF@() {}
