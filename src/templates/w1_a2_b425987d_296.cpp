// Family template (generated from the parsed destructor shape <n(o,<n(<ns>)>,<n(<ns>)>)>): MW C++ non-virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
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
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    s32 unk0;
    ~CD_@A0@();
};
#endif
struct UnkObj3_@SELF@ {
    ~UnkObj3_@SELF@() {
        if (f4 != 0) {
            f4->release();
        }
    }
#if (@N3@) - (@N3@) > 0
    u8 pad1[(@N3@) - (@N3@)];
#endif
    UnkSpCountedBase* f4;
};
struct UnkObj2_@SELF@ {
    ~UnkObj2_@SELF@() {}
#if (@N3@) - (@N2@) > 0
    u8 pad1[(@N3@) - (@N2@)];
#endif
    UnkObj3_@SELF@ m5;
};
struct UnkObj8_@SELF@ {
    ~UnkObj8_@SELF@() {
        if (f9 != 0) {
            f9->release();
        }
    }
#if (@N1@) - (@N1@) > 0
    u8 pad1[(@N1@) - (@N1@)];
#endif
    UnkSpCountedBase* f9;
};
struct UnkObj7_@SELF@ {
    ~UnkObj7_@SELF@() {}
#if (@N1@) - (@N0@) > 0
    u8 pad1[(@N1@) - (@N0@)];
#endif
    UnkObj8_@SELF@ m10;
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    UnkObj7_@SELF@ m11;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad2[(@N2@) - (@N1@ + 4)];
#endif
    UnkObj2_@SELF@ m6;
#if (@N4@) - (@N3@ + 4) > 0
    u8 pad3[(@N4@) - (@N3@ + 4)];
#endif
    CD_@A0@ m1;
};
CD_@SELF@::~CD_@SELF@() {}
