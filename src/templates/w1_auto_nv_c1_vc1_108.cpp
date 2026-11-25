// Family template (generated from the parsed shape w1_auto_nv_c1_vc1_108): MW C++ non-virtual destructor.
// Classes are placeholders named C_<vtable address> (inline destructors) or CD_<destructor address> (out of
// line). Member offsets are @N@ integers; member sizes are unknown and modelled with u8 padding.
// Deleting path calls operator delete (__dl__FPv). funcs called with this are address-named externs.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
#if @N1@ - @N0@ > 0
    u8 unk0[@N1@ - @N0@];
#endif
    virtual ~C_@A0@() {}
};
#endif
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ - (0) > 0
    u8 pad0[@N0@ - (0)];
#endif
    C_@A0@ m1;
};
CD_@SELF@::~CD_@SELF@() {
    func_@A1@(this);
}
