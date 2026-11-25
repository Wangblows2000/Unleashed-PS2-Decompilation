// Family template (generated from the parsed destructor shape <v(<n(<ns>)>,o)>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_W1_SP_COUNTED_BASE
#define DEF_W1_SP_COUNTED_BASE
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) {
            destroy();
        }
    }
};
#endif
struct UnkObj2_@SELF@ {
    ~UnkObj2_@SELF@() {
        if (f3 != 0) {
            f3->release();
        }
    }
#if (@N3@) - (@N3@) > 0
    u8 pad1[(@N3@) - (@N3@)];
#endif
    UnkSpCountedBase* f3;
};
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {}
#if (@N3@) - (@N2@) > 0
    u8 pad1[(@N3@) - (@N2@)];
#endif
    UnkObj2_@SELF@ m4;
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    s32 unk0;
    ~CD_@A1@();
};
#endif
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
    CD_@A1@ m6;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad3[(@N2@) - (@N1@ + 4)];
#endif
    UnkObj1_@SELF@ m5;
};
#endif
C_@A0@::~C_@A0@() {}
