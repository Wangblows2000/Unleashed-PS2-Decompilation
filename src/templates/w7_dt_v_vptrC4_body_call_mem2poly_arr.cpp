// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@, no base, vptr at +0xC4 after
// the data) with a user body func_@A1@(this); members: polymorphic C_@A2@ at +0x20 and +0x30 (inline empty
// destructors, vptr at +0xC inside) and an array of 2 x 0x40-byte CD_@A3@ at +0x40 (__destroy_arr).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
    u8 unk0[0xC];
    virtual ~C_@A2@() {}
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    u8 d[0x40];
    ~CD_@A3@();
};
#endif
struct C_@A0@ {
    u8 pad0[0x20];
    C_@A2@ m20;
    C_@A2@ m30;
    CD_@A3@ a[2];
    s32 pad1;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A1@(this);
}
