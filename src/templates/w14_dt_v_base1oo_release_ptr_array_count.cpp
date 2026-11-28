// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0x1C) : CD_@A1@ (out of line,
// flags 0; data before its vptr). User body: for each of the 24 object pointers at +@N0@: if set, set bit 0 of
// the object's u16 at +4, clear the pointer and decrement the count at +@N1@. Class names are placeholders.
// the object's u16 at +4, clear the pointer and decrement the count at +@N1@. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct UnkObj_@SELF@ {
    u32 unk0;
    u16 flags;
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[0x1C];
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
#if @N0@ - 0x20 > 0
    u8 pad0[@N0@ - 0x20];
#endif
    UnkObj_@SELF@* objs[24];
#if @N1@ - @N0@ - 96 > 0
    u8 pad1[@N1@ - @N0@ - 96];
#endif
    s32 count;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    for (u32 i = 0; i < 24; i++) {
        if (objs[i]) {
            objs[i]->flags |= 1;
            objs[i] = 0;
            count--;
        }
    }
}
