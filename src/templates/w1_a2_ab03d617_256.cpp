// Family template (generated from the parsed destructor shape <v(<v+B>,<n(<ns>)>)|v+B>): MW C++ virtual destructor.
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
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if (@N0@) - (0) > 0
    u8 unk0[(@N0@) - (0)];
#endif
    virtual ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
#if (@N0@) - (@N0@ + 4) > 0
    u8 pad1[(@N0@) - (@N0@ + 4)];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ {
#if (@N3@) - (@N3@) > 0
    u8 unk0[(@N3@) - (@N3@)];
#endif
    virtual ~CD_@A4@();
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ : CD_@A4@ {
#if (@N3@) - (@N3@ + 4) > 0
    u8 pad1[(@N3@) - (@N3@ + 4)];
#endif
    virtual ~C_@A3@() {}
};
#endif
struct UnkObj3_@SELF@ {
    ~UnkObj3_@SELF@() {
        if (f4 != 0) {
            f4->release();
        }
    }
#if (@N2@) - (@N2@) > 0
    u8 pad1[(@N2@) - (@N2@)];
#endif
    UnkSpCountedBase* f4;
};
struct UnkObj2_@SELF@ {
    ~UnkObj2_@SELF@() {}
#if (@N2@) - (@N1@) > 0
    u8 pad1[(@N2@) - (@N1@)];
#endif
    UnkObj3_@SELF@ m5;
};
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    UnkObj2_@SELF@ m6;
#if (@N3@) - (@N2@ + 4) > 0
    u8 pad3[(@N3@) - (@N2@ + 4)];
#endif
    C_@A3@ m1;
};
#endif
C_@A0@::~C_@A0@() {}
