// Family template (generated from the parsed destructor shape <v(<v>,<v>,<v>,<v>)|v+B>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
#if (@N0@) - (@N0@ + 4) > 0
    u8 pad1[(@N0@) - (@N0@ + 4)];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (@N8@) - (@N7@) > 0
    u8 pad1[(@N8@) - (@N7@)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (@N6@) - (@N5@) > 0
    u8 pad1[(@N6@) - (@N5@)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (@N4@) - (@N3@) > 0
    u8 pad1[(@N4@) - (@N3@)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (@N2@) - (@N1@) > 0
    u8 pad1[(@N2@) - (@N1@)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    C_@A3@ m4;
#if (@N3@) - (@N2@ + 4) > 0
    u8 pad3[(@N3@) - (@N2@ + 4)];
#endif
    C_@A3@ m3;
#if (@N5@) - (@N4@ + 4) > 0
    u8 pad4[(@N5@) - (@N4@ + 4)];
#endif
    C_@A3@ m2;
#if (@N7@) - (@N6@ + 4) > 0
    u8 pad5[(@N7@) - (@N6@ + 4)];
#endif
    C_@A3@ m1;
};
#endif
C_@A0@::~C_@A0@() {}
