// Family template: func_@A4@(list, key, new C_@A1@(D_@A2@)) where the key is built from the address D_@A3@
// through a one-word key object (s32, passed sign-extended as a 64-bit long), and C_@A1@ (vtable @A1@, size
// @N0@) derives from C_@A0@ (vtable @A0@, inline empty constructor) and takes a 3-float vector by value
// (ld+lwc1 copy) into x/y/z, clearing the byte at +0x10. The first argument is unused. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_UNKVEC3_ARR
#define DEF_W3_UNKVEC3_ARR
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ {
    C_@A0@() {}
    virtual ~C_@A0@();
};
#endif
struct C_@A1@ : C_@A0@ {
    f32 x, y, z;
    u8 unk10;
    u8 pad[@N0@ - 0x11];
    C_@A1@(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_@A1@();
};
extern "C" {
extern UnkVec3Arr D_@A2@;
extern u8 D_@A3@[];
void func_@A4@(void* list, long key, C_@A0@* obj);
}
extern "C" void func_@SELF@(void* self, void* list) {
    UnkKeyFromAddr k(D_@A3@);
    func_@A4@(list, k.v, new C_@A1@(D_@A2@));
}
