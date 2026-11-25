// Family template (generated from the parsed destructor shape <vk14>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    virtual ~C_@A0@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
};
#endif
C_@A0@::~C_@A0@() {
        unk_v3();
}
