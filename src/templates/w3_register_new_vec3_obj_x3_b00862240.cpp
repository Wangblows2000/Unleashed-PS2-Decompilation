// Family template: three consecutive registrations func_0010C250(list, key, new C_<vt>(D_<vec>)) as in
// w3_register_new_vec3_obj (base class C_00862240, the overlay copy of the base vtable, and registration function fixed): per item k the key comes
// from an address (one-word key object, sign-extended to long) and C_<vt> (size 0x18) takes a 3-float vector by
// value into x/y/z and clears the byte at +0x10. Items: (@A0@, @A1@, @A2@), (@A3@, @A4@, @A5@), (@A6@, @A7@, @A8@)
// = (vtable, vector, key address). First argument unused. Names unknown.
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
#ifndef DEF_C_00862240
#define DEF_C_00862240
struct C_00862240 {
    C_00862240() {}
    virtual ~C_00862240();
};
extern "C" void func_0010C250(void* list, long key, C_00862240* obj);
#endif
#ifndef DEF_C_@A0@
#define DEF_C_@A0@
struct C_@A0@ : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_@A0@(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_@A0@();
};
#endif
extern "C" {
extern UnkVec3Arr D_@A1@;
extern u8 D_@A2@[];
}
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_@A3@(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_@A3@();
};
#endif
extern "C" {
extern UnkVec3Arr D_@A4@;
extern u8 D_@A5@[];
}
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_@A6@(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_@A6@();
};
#endif
extern "C" {
extern UnkVec3Arr D_@A7@;
extern u8 D_@A8@[];
}
extern "C" void func_@SELF@(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_@A2@);
        func_0010C250(list, k.v, new C_@A0@(D_@A1@));
    }
    {
        UnkKeyFromAddr k(D_@A5@);
        func_0010C250(list, k.v, new C_@A3@(D_@A4@));
    }
    {
        UnkKeyFromAddr k(D_@A8@);
        func_0010C250(list, k.v, new C_@A6@(D_@A7@));
    }
}
