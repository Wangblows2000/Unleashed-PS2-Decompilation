// Family template (generated from the parsed shape w1_auto_v_c0_oo_100): MW C++ virtual destructor.
// Classes are placeholders named C_<vtable address> (inline destructors) or CD_<destructor address> (out of
// line). Member offsets are @N@ integers; member sizes are unknown and modelled with u8 padding.
// Deleting path calls operator delete (__dl__FPv). funcs called with this are address-named externs.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    s32 unk0;
    ~CD_@A1@();
};
#endif
struct C_@A0@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~C_@A0@();
#if @N1@ - (@N0@ + 4) > 0
    u8 pad0[@N1@ - (@N0@ + 4)];
#endif
    CD_@A1@ m1;
};
C_@A0@::~C_@A0@() {}
