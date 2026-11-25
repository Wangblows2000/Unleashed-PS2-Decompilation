// Family template (generated from the parsed destructor shape <vcc(<n(<ns>)>,<n(<ns>)>,<n(<ns>)>,<v>,<v>,<v>,<v>,<v>,<v>)+B>): MW C++ virtual destructor.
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
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if 0 > 0
    u8 unk0[0];
#endif
    virtual ~CD_@A1@();
};
#endif
struct UnkObj2_@SELF@ {
    ~UnkObj2_@SELF@() {
        if (f3 != 0) {
            f3->release();
        }
    }
#if (5340) - (5340) > 0
    u8 pad1[(5340) - (5340)];
#endif
    UnkSpCountedBase* f3;
};
struct UnkObj1_@SELF@ {
    ~UnkObj1_@SELF@() {}
#if (5340) - (5336) > 0
    u8 pad1[(5340) - (5336)];
#endif
    UnkObj2_@SELF@ m4;
};
struct UnkObj7_@SELF@ {
    ~UnkObj7_@SELF@() {
        if (f8 != 0) {
            f8->release();
        }
    }
#if (5248) - (5248) > 0
    u8 pad1[(5248) - (5248)];
#endif
    UnkSpCountedBase* f8;
};
struct UnkObj6_@SELF@ {
    ~UnkObj6_@SELF@() {}
#if (5248) - (5244) > 0
    u8 pad1[(5248) - (5244)];
#endif
    UnkObj7_@SELF@ m9;
};
struct UnkObj12_@SELF@ {
    ~UnkObj12_@SELF@() {
        if (f13 != 0) {
            f13->release();
        }
    }
#if (5240) - (5240) > 0
    u8 pad1[(5240) - (5240)];
#endif
    UnkSpCountedBase* f13;
};
struct UnkObj11_@SELF@ {
    ~UnkObj11_@SELF@() {}
#if (5240) - (5236) > 0
    u8 pad1[(5240) - (5236)];
#endif
    UnkObj12_@SELF@ m14;
};
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (5228) - (5216) > 0
    u8 pad1[(5228) - (5216)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (5196) - (5184) > 0
    u8 pad1[(5196) - (5184)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (5164) - (5152) > 0
    u8 pad1[(5164) - (5152)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (5068) - (5056) > 0
    u8 pad1[(5068) - (5056)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (4924) - (4912) > 0
    u8 pad1[(4924) - (4912)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if (4908) - (4896) > 0
    u8 pad1[(4908) - (4896)];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : CD_@A1@ {
#if (0) - (0 + 4) > 0
    u8 pad1[(0) - (0 + 4)];
#endif
    virtual ~C_@A0@();
#if (4896) - (0 + 4) > 0
    u8 pad2[(4896) - (0 + 4)];
#endif
    C_@A4@ m21;
#if (4912) - (4908 + 4) > 0
    u8 pad3[(4912) - (4908 + 4)];
#endif
    C_@A4@ m20;
#if (5056) - (4924 + 4) > 0
    u8 pad4[(5056) - (4924 + 4)];
#endif
    C_@A4@ m19;
#if (5152) - (5068 + 4) > 0
    u8 pad5[(5152) - (5068 + 4)];
#endif
    C_@A4@ m18;
#if (5184) - (5164 + 4) > 0
    u8 pad6[(5184) - (5164 + 4)];
#endif
    C_@A4@ m17;
#if (5216) - (5196 + 4) > 0
    u8 pad7[(5216) - (5196 + 4)];
#endif
    C_@A4@ m16;
#if (5236) - (5228 + 4) > 0
    u8 pad8[(5236) - (5228 + 4)];
#endif
    UnkObj11_@SELF@ m15;
#if (5244) - (5240 + 4) > 0
    u8 pad9[(5244) - (5240 + 4)];
#endif
    UnkObj6_@SELF@ m10;
#if (5336) - (5248 + 4) > 0
    u8 pad10[(5336) - (5248 + 4)];
#endif
    UnkObj1_@SELF@ m5;
};
#endif
C_@A0@::~C_@A0@() {
        func_@A2@(this);
    func_@A3@(this);
}
