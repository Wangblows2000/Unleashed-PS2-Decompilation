// Family template (generated from the parsed destructor shape <n(<nf>)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {
        if (f2a & 1) {
            delete f2b;
        }
    }
#if (@N0@) - (@N0@) > 0
    u8 pad1[(@N0@) - (@N0@)];
#endif
    u32 f2a;
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    u8* f2b;
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    UnkObj1_@SELF@ m3;
};
CD_@SELF@::~CD_@SELF@() {}
