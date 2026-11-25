// Family template: two consecutive registrations, each func_@A4@(list, key, new C_<vt>(D_<vec>)) as in
// w3_register_new_vec3_obj: key from address D_@A3@ / D_@A7@ via a one-word key object (sign-extended to long);
// objects C_@A1@ / C_@A5@ (size 0x18) derive from C_@A0@ (inline empty constructor) and take a 3-float vector
// by value (D_@A2@ / D_@A6@) into x/y/z, clearing the byte at +0x10. First argument unused. Names unknown.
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
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : C_@A0@ {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_@A1@(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_@A1@();
};
#endif
#ifndef DEF_C_@A5@
#define DEF_C_@A5@
struct C_@A5@ : C_@A0@ {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_@A5@(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_@A5@();
};
#endif
extern "C" {
extern UnkVec3Arr D_@A2@;
extern u8 D_@A3@[];
extern UnkVec3Arr D_@A6@;
extern u8 D_@A7@[];
void func_@A4@(void* list, long key, C_@A0@* obj);
}
extern "C" void func_@SELF@(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_@A3@);
        func_@A4@(list, k.v, new C_@A1@(D_@A2@));
    }
    {
        UnkKeyFromAddr k(D_@A7@);
        func_@A4@(list, k.v, new C_@A5@(D_@A6@));
    }
}
