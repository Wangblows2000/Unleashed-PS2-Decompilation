// Family template: MW C++ non-virtual destructor of CD_@SELF@, an array holder {u32 unk0; u32 count at +4; element
// array at +8} of 32-byte elements (inline empty destructor) with a member at +0 of class C_@A0@ (vptr +0xC, inline empty destructor). User body: destroy the
// elements from the back with explicit qualified destructor calls, clear the count, free the array with operator delete if
// set. Deleting path calls operator delete. Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
void operator delete(void* p);
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
    u8 unk0[0xC];
    virtual ~C_@A0@() {}
};
#endif
struct UnkE_@SELF@ {
    C_@A0@ m;
    u8 unk10[0x10];
    ~UnkE_@SELF@() {}
};
struct CD_@SELF@ {
    u32 unk0;
    u32 count;
    UnkE_@SELF@* data;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    UnkE_@SELF@* b = data;
    UnkE_@SELF@* e = b + count;
    while (b < e) {
        (--e)->UnkE_@SELF@::~UnkE_@SELF@();
    }
    count = 0;
    if (data) {
        operator delete(data);
    }
}
