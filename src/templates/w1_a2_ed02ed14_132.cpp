// Family template (generated from the parsed destructor shape <nc(<n(<n(<npNoneD>)>)>)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self);
struct UnkObj3_@SELF@ {
    ~UnkObj3_@SELF@() {
        if (f4 != 0) {
            delete f4;
        }
    }
#if (@N1@) - (@N0@) > 0
    u8 pad1[(@N1@) - (@N0@)];
#endif
    u8* f4;
};
struct UnkObj2_@SELF@ {
    ~UnkObj2_@SELF@() {}
#if (@N0@) - (@N0@) > 0
    u8 pad1[(@N0@) - (@N0@)];
#endif
    UnkObj3_@SELF@ m5;
};
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {}
#if (@N0@) - (@N0@) > 0
    u8 pad1[(@N0@) - (@N0@)];
#endif
    UnkObj2_@SELF@ m6;
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    UnkObj1_@SELF@ m7;
};
CD_@SELF@::~CD_@SELF@() {
        func_@A0@(this);
}
