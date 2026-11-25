// Family template (generated from the parsed shape w1_auto_nv_c3_e_100): MW C++ non-virtual destructor.
// Classes are placeholders named C_<vtable address> (inline destructors) or CD_<destructor address> (out of
// line). Member offsets are @N@ integers; member sizes are unknown and modelled with u8 padding.
// Deleting path calls operator delete (__dl__FPv). funcs called with this are address-named externs.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@A1@(void* self);
extern "C" void func_@A2@(void* self);
struct CD_@SELF@ {
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(this);
    func_@A1@(this);
    func_@A2@(this);
}
