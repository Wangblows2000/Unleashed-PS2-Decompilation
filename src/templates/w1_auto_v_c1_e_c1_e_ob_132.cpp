// Family template (generated from the parsed shape w1_auto_v_c1_e_c1_e_ob_132): MW C++ virtual destructor.
// Classes are placeholders named C_<vtable address> (inline destructors) or CD_<destructor address> (out of
// line). Member offsets are @N@ integers; member sizes are unknown and modelled with u8 padding.
// Deleting path calls operator delete (__dl__FPv). funcs called with this are address-named externs.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A2@();
};
#endif
struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() {
        func_@A3@(this);
    }
};
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A4@(this);
}
