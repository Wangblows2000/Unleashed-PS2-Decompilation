// Family template (generated from the parsed destructor shape <vpNonepNone>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* p);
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
    void* f1;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad3[(@N2@) - (@N1@ + 4)];
#endif
    void* f2;
};
#endif
C_@A0@::~C_@A0@() {
        if (f1 != 0) {
        func_@A1@(f1);
    }
    if (f2 != 0) {
        func_@A1@(f2);
    }
}
