// Family template (generated from the parsed destructor shape <ncp1z(o0)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    s32 unk0;
    ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    s32 unk0;
    ~CD_@A2@();
};
#endif
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (0) - (0) > 0
    u8 pad1[(0) - (0)];
#endif
    CD_@A2@ m2;
#if (@N0@) - (4) > 0
    u8 pad2[(@N0@) - (4)];
#endif
    CD_@A1@* f1;
};
CD_@SELF@::~CD_@SELF@() {
        func_@A0@(this);
    if (f1 != 0) {
        delete f1; f1 = 0;
    }
}
