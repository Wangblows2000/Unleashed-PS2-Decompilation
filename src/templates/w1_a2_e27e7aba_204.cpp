// Family template (generated from the parsed destructor shape <v(<v+B>,<v>,<v+B>)|v+B>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if (@N0@) - (0) > 0
    u8 unk0[(@N0@) - (0)];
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
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ {
#if (@N5@) - (@N4@) > 0
    u8 unk0[(@N5@) - (@N4@)];
#endif
    virtual ~CD_@A4@();
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ : CD_@A4@ {
#if (@N5@) - (@N5@ + 4) > 0
    u8 pad1[(@N5@) - (@N5@ + 4)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A5@
#define DEF_C_@A5@
struct C_@A5@ {
#if (@N3@) - (@N2@) > 0
    u8 pad1[(@N3@) - (@N2@)];
#endif
    virtual ~C_@A5@() {}
};
#endif
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ {
#if (@N1@) - (@N1@) > 0
    u8 unk0[(@N1@) - (@N1@)];
#endif
    virtual ~CD_@A7@();
};
#endif
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ : CD_@A7@ {
#if (@N1@) - (@N1@ + 4) > 0
    u8 pad1[(@N1@) - (@N1@ + 4)];
#endif
    virtual ~C_@A6@() {}
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    C_@A6@ m3;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad3[(@N2@) - (@N1@ + 4)];
#endif
    C_@A5@ m2;
#if (@N4@) - (@N3@ + 4) > 0
    u8 pad4[(@N4@) - (@N3@ + 4)];
#endif
    C_@A3@ m1;
};
#endif
C_@A0@::~C_@A0@() {}
