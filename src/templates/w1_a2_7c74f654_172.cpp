// Family template (generated from the parsed destructor shape <npNonez(<v>,<v>,<v>)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p);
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
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (@N1@) - (@N0@) > 0
    u8 pad1[(@N1@) - (@N0@)];
#endif
    virtual ~C_@A1@() {}
};
#endif
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    C_@A1@ m4;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad2[(@N2@) - (@N1@ + 4)];
#endif
    C_@A1@ m3;
#if (@N4@) - (@N3@ + 4) > 0
    u8 pad3[(@N4@) - (@N3@ + 4)];
#endif
    C_@A1@ m2;
#if (@N6@) - (@N5@ + 4) > 0
    u8 pad4[(@N6@) - (@N5@ + 4)];
#endif
    void* f1;
};
CD_@SELF@::~CD_@SELF@() {
        if (f1 != 0) {
        func_@A0@(f1); f1 = 0;
    }
}
