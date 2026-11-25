// Family template: deletes a polymorphic object held at this+0x18 whose virtual destructor is its first
// virtual function (vtable +0x8), vptr at +0. Called with flags 1 (deleting). No relocations.
// Enclosing class and real names unknown; free function with the address-based name.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_DELETE_M18_VSLOT8
#define DEF_W4_DELETE_M18_VSLOT8
struct W4UnkPoly0 {
    virtual ~W4UnkPoly0();
};
struct W4UnkHolder18 {
    u8 unk0[0x18];
    W4UnkPoly0* unk18;
};
#endif
extern "C" void func_@SELF@(W4UnkHolder18* self) {
    delete self->unk18;
}
