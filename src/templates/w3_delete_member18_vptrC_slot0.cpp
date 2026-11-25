// Family template: deletes a polymorphic object held at this+0x18. The pointee's vptr is at +0xC (after 0xC
// bytes of data) and its virtual destructor is the first virtual (vtable +8), called with flags 1 (deleting).
// No relocations: all instances are byte-identical. Enclosing class and real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_DELETE_MEMBER18_VPTRC_SLOT0
#define DEF_W3_DELETE_MEMBER18_VPTRC_SLOT0
struct UnkPolyVptrC {
    u8 unk0[0xC];
    virtual ~UnkPolyVptrC();
};
struct UnkHolder18VptrC {
    u8 unk0[0x18];
    UnkPolyVptrC* unk18;
};
#endif
extern "C" void func_@SELF@(UnkHolder18VptrC* self) {
    delete self->unk18;
}
