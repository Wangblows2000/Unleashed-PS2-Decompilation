// Family template (generated from the parsed destructor shape <v(<n(<n(<npNoneD>)>)>,<n(<ns>)>)|v>): MW C++ virtual destructor.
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
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (@N0@) - (0) > 0
    u8 pad1[(@N0@) - (0)];
#endif
    virtual ~C_@A1@() {}
};
#endif
struct UnkObj3_@SELF@ {
    ~UnkObj3_@SELF@() {
        if (f4 != 0) {
            delete f4;
        }
    }
#if (@N4@) - (@N3@) > 0
    u8 pad1[(@N4@) - (@N3@)];
#endif
    u8* f4;
};
struct UnkObj2_@SELF@ {
    ~UnkObj2_@SELF@() {}
#if (@N3@) - (@N3@) > 0
    u8 pad1[(@N3@) - (@N3@)];
#endif
    UnkObj3_@SELF@ m5;
};
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {}
#if (@N3@) - (@N3@) > 0
    u8 pad1[(@N3@) - (@N3@)];
#endif
    UnkObj2_@SELF@ m6;
};
struct UnkObj9_@SELF@ {
    ~UnkObj9_@SELF@() {
        if (f10 != 0) {
            f10->release();
        }
    }
#if (@N2@) - (@N2@) > 0
    u8 pad1[(@N2@) - (@N2@)];
#endif
    UnkSpCountedBase* f10;
};
struct UnkObj8_@SELF@ {
    ~UnkObj8_@SELF@() {}
#if (@N2@) - (@N1@) > 0
    u8 pad1[(@N2@) - (@N1@)];
#endif
    UnkObj9_@SELF@ m11;
};
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    UnkObj8_@SELF@ m12;
#if (@N3@) - (@N2@ + 4) > 0
    u8 pad3[(@N3@) - (@N2@ + 4)];
#endif
    UnkObj1_@SELF@ m7;
};
#endif
C_@A0@::~C_@A0@() {}
