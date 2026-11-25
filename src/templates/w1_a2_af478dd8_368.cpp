// Family template (generated from the parsed destructor shape <v(<v>,<v>,<v>,<v>,<v>,<v>,<n(<ns>)>)|v+B>): MW C++ virtual destructor.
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
#if 0 > 0
    u8 unk0[0];
#endif
    virtual ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
#if (0) - (0 + 4) > 0
    u8 pad1[(0) - (0 + 4)];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (252) - (240) > 0
    u8 pad1[(252) - (240)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (236) - (224) > 0
    u8 pad1[(236) - (224)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (220) - (208) > 0
    u8 pad1[(220) - (208)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (204) - (192) > 0
    u8 pad1[(204) - (192)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (188) - (176) > 0
    u8 pad1[(188) - (176)];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if (172) - (160) > 0
    u8 pad1[(172) - (160)];
#endif
    virtual ~C_@A3@() {}
};
#endif
struct UnkObj8_@SELF@ {
    ~UnkObj8_@SELF@() {
        if (f9 != 0) {
            f9->release();
        }
    }
#if (144) - (144) > 0
    u8 pad1[(144) - (144)];
#endif
    UnkSpCountedBase* f9;
};
struct UnkObj7_@SELF@ {
    ~UnkObj7_@SELF@() {}
#if (144) - (140) > 0
    u8 pad1[(144) - (140)];
#endif
    UnkObj8_@SELF@ m10;
};
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
#if (140) - (0 + 4) > 0
    u8 pad2[(140) - (0 + 4)];
#endif
    UnkObj7_@SELF@ m11;
#if (160) - (144 + 4) > 0
    u8 pad3[(160) - (144 + 4)];
#endif
    C_@A3@ m6;
#if (176) - (172 + 4) > 0
    u8 pad4[(176) - (172 + 4)];
#endif
    C_@A3@ m5;
#if (192) - (188 + 4) > 0
    u8 pad5[(192) - (188 + 4)];
#endif
    C_@A3@ m4;
#if (208) - (204 + 4) > 0
    u8 pad6[(208) - (204 + 4)];
#endif
    C_@A3@ m3;
#if (224) - (220 + 4) > 0
    u8 pad7[(224) - (220 + 4)];
#endif
    C_@A3@ m2;
#if (240) - (236 + 4) > 0
    u8 pad8[(240) - (236 + 4)];
#endif
    C_@A3@ m1;
};
#endif
C_@A0@::~C_@A0@() {}
