// Family template (generated from the parsed destructor shape <v(<v>,<v>)|v(o,o)+B>): MW C++ virtual destructor.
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
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    s32 unk0;
    ~CD_@A3@();
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    s32 unk0;
    ~CD_@A3@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
#if (@N0@) - (@N0@ + 4) > 0
    u8 pad1[(@N0@) - (@N0@ + 4)];
#endif
    virtual ~C_@A1@() {}
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    CD_@A3@ m2;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad3[(@N2@) - (@N1@ + 4)];
#endif
    CD_@A3@ m1;
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (@N6@) - (@N5@) > 0
    u8 pad1[(@N6@) - (@N5@)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (@N4@) - (@N3@) > 0
    u8 pad1[(@N4@) - (@N3@)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if (@N3@) - (@N2@ + 4) > 0
    u8 pad4[(@N3@) - (@N2@ + 4)];
#endif
    C_@A4@ m4;
#if (@N5@) - (@N4@ + 4) > 0
    u8 pad5[(@N5@) - (@N4@ + 4)];
#endif
    C_@A4@ m3;
};
#endif
C_@A0@::~C_@A0@() {}
