// Family template (generated from the parsed destructor shape <v(<n(<ns>)>,<v>,<n(<ns>)>,<n(<v>)>,<n(<v>)>)>): MW C++ virtual destructor.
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
#if (280) - (280) > 0
    u8 pad1[(280) - (280)];
#endif
    UnkSpCountedBase* f3;
};
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {}
#if (280) - (276) > 0
    u8 pad1[(280) - (276)];
#endif
    UnkObj2_@SELF@ m4;
};
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (252) - (240) > 0
    u8 pad1[(252) - (240)];
#endif
    virtual ~C_@A1@() {}
};
#endif
struct UnkObj8_@SELF@ {
    ~UnkObj8_@SELF@() {
        if (f9 != 0) {
            f9->release();
        }
    }
#if (220) - (220) > 0
    u8 pad1[(220) - (220)];
#endif
    UnkSpCountedBase* f9;
};
struct UnkObj7_@SELF@ {
    ~UnkObj7_@SELF@() {}
#if (220) - (216) > 0
    u8 pad1[(220) - (216)];
#endif
    UnkObj8_@SELF@ m10;
};
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (140) - (128) > 0
    u8 pad1[(140) - (128)];
#endif
    virtual ~C_@A1@() {}
};
#endif
struct UnkObj12_@SELF@ {
    ~UnkObj12_@SELF@() {}
#if (128) - (112) > 0
    u8 pad1[(128) - (112)];
#endif
    C_@A1@ m13;
};
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if (44) - (32) > 0
    u8 pad1[(44) - (32)];
#endif
    virtual ~C_@A1@() {}
};
#endif
struct UnkObj15_@SELF@ {
    ~UnkObj15_@SELF@() {}
#if (32) - (16) > 0
    u8 pad1[(32) - (16)];
#endif
    C_@A1@ m16;
};
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
#if (0) - (0) > 0
    u8 pad1[(0) - (0)];
#endif
    virtual ~C_@A0@();
#if (16) - (0 + 4) > 0
    u8 pad2[(16) - (0 + 4)];
#endif
    UnkObj15_@SELF@ m17;
#if (112) - (44 + 4) > 0
    u8 pad3[(112) - (44 + 4)];
#endif
    UnkObj12_@SELF@ m14;
#if (216) - (140 + 4) > 0
    u8 pad4[(216) - (140 + 4)];
#endif
    UnkObj7_@SELF@ m11;
#if (240) - (220 + 4) > 0
    u8 pad5[(240) - (220 + 4)];
#endif
    C_@A1@ m6;
#if (276) - (252 + 4) > 0
    u8 pad6[(276) - (252 + 4)];
#endif
    UnkObj1_@SELF@ m5;
};
#endif
C_@A0@::~C_@A0@() {}
