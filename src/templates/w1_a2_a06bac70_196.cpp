// Family template (generated from the parsed destructor shape <vpNonezpNonezpNonezpNonez+B>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* p);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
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
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    void* f4;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad3[(@N2@) - (@N1@ + 4)];
#endif
    void* f3;
#if (@N3@) - (@N2@ + 4) > 0
    u8 pad4[(@N3@) - (@N2@ + 4)];
#endif
    void* f2;
#if (@N4@) - (@N3@ + 4) > 0
    u8 pad5[(@N4@) - (@N3@ + 4)];
#endif
    void* f1;
};
#endif
C_@A0@::~C_@A0@() {
        if (f1 != 0) {
        func_@A2@(f1); f1 = 0;
    }
    if (f2 != 0) {
        func_@A2@(f2); f2 = 0;
    }
    if (f3 != 0) {
        func_@A2@(f3); f3 = 0;
    }
    if (f4 != 0) {
        func_@A2@(f4); f4 = 0;
    }
}
