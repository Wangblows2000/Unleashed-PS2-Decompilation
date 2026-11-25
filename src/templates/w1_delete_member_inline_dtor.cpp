// Family template: deletes the object held at holder+@N0@. Its class C_@A0@ (vtable @A0@, vptr at @N1@) has an
// inline, non-virtual destructor and derives from CD_@A1@, whose destructor is out of line (flags 0). The
// enclosing class and the function's real name are unknown; a free function with the address-based name is used.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N1@ > 0
    u8 unk0[@N1@];
#endif
    virtual void unk_v0();
    ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    ~C_@A0@() {}
};
struct UnkHolder_@SELF@ {
    u8 unk0[@N0@];
    C_@A0@* p;
};
extern "C" void func_@SELF@(UnkHolder_@SELF@* self) {
    delete self->p;
}
