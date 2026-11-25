// Family template (generated from the parsed destructor shape <v|v(<n(o)>)|v>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    virtual ~C_@A2@() {}
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    s32 unk0;
    ~CD_@A3@();
};
#endif
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {}
#if (@N1@) - (@N1@) > 0
    u8 pad1[(@N1@) - (@N1@)];
#endif
    CD_@A3@ m2;
};
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : C_@A2@ {
    virtual ~C_@A1@() {}
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    UnkObj1_@SELF@ m3;
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
#endif
C_@A0@::~C_@A0@() {}
