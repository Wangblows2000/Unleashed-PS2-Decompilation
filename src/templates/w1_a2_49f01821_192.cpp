// Family template (generated from the parsed destructor shape <v(<v>,<npNonez(o)>,o,o)+B>): MW C++ virtual destructor.
// Classes are placeholders: C_<vtable address> (inline destructors), CD_<destructor address> (out of line),
// UnkObj/UnkPoly (layout-only helpers). Offsets are @N@ integers; unknown member sizes are u8 padding.
// UnkSpCountedBase models boost::detail::sp_counted_base (long counts, release/weak_release inline).
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* p);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
#if (@N7@) - (@N6@) > 0
    u8 pad1[(@N7@) - (@N6@)];
#endif
    virtual ~C_@A2@() {}
};
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ {
    s32 unk0;
    ~CD_@A4@();
};
#endif
struct UnkObj2_@SELF@ {
    ~UnkObj2_@SELF@() {
        if (f3 != 0) {
            func_@A3@(f3); f3 = 0;
        }
    }
#if (@N4@) - (@N3@) > 0
    u8 pad1[(@N4@) - (@N3@)];
#endif
    void* f3;
#if (@N5@) - (@N4@ + 4) > 0
    u8 pad2[(@N5@) - (@N4@ + 4)];
#endif
    CD_@A4@ m4;
};
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ {
    s32 unk0;
    ~CD_@A5@();
};
#endif
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ {
    s32 unk0;
    ~CD_@A6@();
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : CD_@A1@ {
#if (@N0@) - (@N0@ + 4) > 0
    u8 pad1[(@N0@) - (@N0@ + 4)];
#endif
    virtual ~C_@A0@();
#if (@N1@) - (@N0@ + 4) > 0
    u8 pad2[(@N1@) - (@N0@ + 4)];
#endif
    CD_@A6@ m7;
#if (@N2@) - (@N1@ + 4) > 0
    u8 pad3[(@N2@) - (@N1@ + 4)];
#endif
    CD_@A5@ m6;
#if (@N3@) - (@N2@ + 4) > 0
    u8 pad4[(@N3@) - (@N2@ + 4)];
#endif
    UnkObj2_@SELF@ m5;
#if (@N6@) - (@N5@ + 4) > 0
    u8 pad5[(@N6@) - (@N5@ + 4)];
#endif
    C_@A2@ m1;
};
#endif
C_@A0@::~C_@A0@() {}
