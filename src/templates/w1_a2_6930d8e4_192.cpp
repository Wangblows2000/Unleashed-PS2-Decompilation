// Family template (generated from the parsed destructor shape <v(<nf>,<nf>)|v|v>): MW C++ virtual destructor.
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
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : C_@A2@ {
    virtual ~C_@A1@() {}
};
#endif
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {
        if (f2a & 1) {
            delete f2b;
        }
    }
#if (@N3@) - (@N3@) > 0
    u8 pad1[(@N3@) - (@N3@)];
#endif
    u32 f2a;
#if (@N4@) - (@N3@ + 4) > 0
    u8 pad2[(@N4@) - (@N3@ + 4)];
#endif
    u8* f2b;
};
struct UnkObj4_@SELF@ {
    ~UnkObj4_@SELF@() {
        if (f5a & 1) {
            delete f5b;
        }
    }
#if (@N1@) - (@N1@) > 0
    u8 pad1[(@N1@) - (@N1@)];
#endif
    u32 f5a;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad2[(@N2@) - (@N1@ + 4)];
#endif
    u8* f5b;
};
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    UnkObj4_@SELF@ m6;
#if (@N3@) - (@N2@ + 4) > 0
    u8 pad3[(@N3@) - (@N2@ + 4)];
#endif
    UnkObj1_@SELF@ m3;
};
#endif
C_@A0@::~C_@A0@() {}
