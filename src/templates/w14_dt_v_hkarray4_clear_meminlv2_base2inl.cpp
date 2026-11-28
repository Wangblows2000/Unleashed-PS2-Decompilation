// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr +0x80 after its data) : UnkA (+0, 0x40 bytes, trivial), UnkB (+0x40,
// inline destructor calling func_@A3@(this); holds a Havok-style array of 4-byte elements at +0). User body:
// clear-and-deallocate the array (free through func_@A1@(D_@A2@, data, capacity * 4, 0x16) unless bit 31 is set;
// data = size = 0; keep bit 30, set bit 31). Members at +0x60 and +0x70 of class C_@A4@ (vptr +0xC, inline empty destructor).
// Interpretation TENTATIVE. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern void* D_@A2@;
extern "C" void func_@A1@(void* mem, void* p, s32 size, s32 cls);
extern "C" void func_@A3@(void* self);
struct W14Elem_@SELF@ {
    u8 unk[4];
};
static inline void W14DeallocChunk_@SELF@(W14Elem_@SELF@* p, s32 n, s32 cls) {
    func_@A1@(D_@A2@, p, n * (s32)sizeof(W14Elem_@SELF@), cls);
}
struct W14HkArr_@SELF@ {
    W14Elem_@SELF@* data;
    s32 size;
    u32 capFlags;
    s32 getCapacity() const { return capFlags & 0x3FFFFFFF; }
    void clearAndDeallocate() {
        if ((capFlags & 0x80000000) == 0) {
            W14DeallocChunk_@SELF@(data, getCapacity(), 0x16);
        }
        data = 0;
        size = 0;
        capFlags = (capFlags & 0x40000000) | 0x80000000;
    }
};
struct UnkB_@SELF@ {
    W14HkArr_@SELF@ arr;
    u8 unkC[0x14];
    ~UnkB_@SELF@() { func_@A3@(this); }
};
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
    u8 unk0[0xC];
    virtual ~C_@A4@() {}
};
#endif
struct UnkA_@SELF@ {
    u8 unk0[0x40];
};
struct C_@A0@ : UnkA_@SELF@, UnkB_@SELF@ {
    C_@A4@ m0;
    C_@A4@ m1;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    arr.clearAndDeallocate();
}
