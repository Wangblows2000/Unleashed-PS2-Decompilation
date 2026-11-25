// Family template (generated from the parsed destructor shape <v(<v>,<v>,<v>,o)>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (@N7@) - (@N6@) > 0
    u8 pad1[(@N7@) - (@N6@)];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (@N5@) - (@N4@) > 0
    u8 pad1[(@N5@) - (@N4@)];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (@N3@) - (@N2@) > 0
    u8 pad1[(@N3@) - (@N2@)];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    s32 unk0;
    ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    CD_@A2@ m4;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad3[(@N2@) - (@N1@ + 4)];
#endif
    C_@A1@ m3;
#if (@N4@) - (@N3@ + 4) > 0
    u8 pad4[(@N4@) - (@N3@ + 4)];
#endif
    C_@A1@ m2;
#if (@N6@) - (@N5@ + 4) > 0
    u8 pad5[(@N6@) - (@N5@ + 4)];
#endif
    C_@A1@ m1;
};
#endif
C_@A0@::~C_@A0@() {}
