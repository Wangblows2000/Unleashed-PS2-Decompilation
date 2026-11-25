// Family template (generated from the parsed destructor shape <npNonez(o)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    s32 unk0;
    ~CD_@A1@();
};
#endif
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    void* f1;
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    CD_@A1@ m2;
};
CD_@SELF@::~CD_@SELF@() {
        if (f1 != 0) {
        func_@A0@(f1); f1 = 0;
    }
}
