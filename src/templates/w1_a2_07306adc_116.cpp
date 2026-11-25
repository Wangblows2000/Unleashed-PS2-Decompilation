// Family template (generated from the parsed destructor shape <n(<nd8>)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct UnkPoly2_@SELF@ {
#if 0 > 0
    u8 unk0[0];
#endif
    virtual ~UnkPoly2_@SELF@();
};
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {
        delete f2;
    }
#if (@N0@) - (@N0@) > 0
    u8 pad1[(@N0@) - (@N0@)];
#endif
    UnkPoly2_@SELF@* f2;
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    UnkObj1_@SELF@ m3;
};
CD_@SELF@::~CD_@SELF@() {}
