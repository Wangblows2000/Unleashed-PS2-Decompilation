// Family template: deletes a polymorphic object held at this+0x18. The pointee's virtual destructor is the
// 4th virtual function (vtable +0x14 in MW's layout: two header words, then three virtuals, then the dtor),
// called with flags 1 (deleting). No relocations: all instances are byte-identical.
// The enclosing class and the member function's real name are unknown; a free function with the
// address-based name is used.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_DELETE_MEMBER18_VSLOT14
#define DEF_DELETE_MEMBER18_VSLOT14
struct UnkPolyVslot14 {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkPolyVslot14();
};
struct UnkHolder18 {
    u8 unk0[0x18];
    UnkPolyVslot14* unk18;
};
#endif
extern "C" void func_@SELF@(UnkHolder18* self) {
    delete self->unk18;
}
