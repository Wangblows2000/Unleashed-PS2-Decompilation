// Family template (generated from the parsed shape w1_auto_nv_c0_oo_oo_vc1_vc1_148): MW C++ non-virtual destructor.
// Classes are placeholders named C_<vtable address> (inline destructors) or CD_<destructor address> (out of
// line). Member offsets are @N@ integers; member sizes are unknown and modelled with u8 padding.
// Deleting path calls operator delete (__dl__FPv). funcs called with this are address-named externs.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
#if @N1@ - @N0@ > 0
    u8 unk0[@N1@ - @N0@];
#endif
    virtual ~C_@A0@() {}
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if @N3@ - @N2@ > 0
    u8 unk0[@N3@ - @N2@];
#endif
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    s32 unk0;
    ~CD_@A2@();
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    s32 unk0;
    ~CD_@A3@();
};
#endif
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ - (0) > 0
    u8 pad0[@N0@ - (0)];
#endif
    C_@A0@ m1;
#if @N2@ - (@N1@ + 4) > 0
    u8 pad1[@N2@ - (@N1@ + 4)];
#endif
    C_@A1@ m2;
#if @N4@ - (@N3@ + 4) > 0
    u8 pad2[@N4@ - (@N3@ + 4)];
#endif
    CD_@A2@ m3;
#if @N5@ - (@N4@ + 4) > 0
    u8 pad3[@N5@ - (@N4@ + 4)];
#endif
    CD_@A3@ m4;
};
CD_@SELF@::~CD_@SELF@() {}
