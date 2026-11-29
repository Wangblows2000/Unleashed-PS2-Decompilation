// Family template: three consecutive registrations func_0010C250(list, key, new C_<vt>(D_<vec>)) as in
// w3_register_new_vec3_obj (base class C_0084A930 and registration function fixed): per item k the key comes
// from an address (one-word key object, sign-extended to long) and C_<vt> (size 0x18) takes a 3-float vector by
// value into x/y/z and sets the byte at +0x10 to 1. Items: (008509D0, 0075D2F0, 007A9938), (008509C0, 0075D300, 007B1EB8), (008509B0, 0075D310, 007B1CD8)
// = (vtable, vector, key address). First argument unused. Names unknown.
// SYMBOL: func_00230CC0
#include "common.h"
#ifndef DEF_W3_UNKVEC3_ARR
#define DEF_W3_UNKVEC3_ARR
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
#endif
#ifndef DEF_C_0084A930
#define DEF_C_0084A930
struct C_0084A930 {
    C_0084A930() {}
    virtual ~C_0084A930();
};
extern "C" void func_0010C250(void* list, long key, C_0084A930* obj);
#endif
#ifndef DEF_C_008509D0
#define DEF_C_008509D0
struct C_008509D0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008509D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_008509D0();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D2F0;
extern u8 D_007A9938[];
}
#ifndef DEF_C_008509C0
#define DEF_C_008509C0
struct C_008509C0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008509C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_008509C0();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D300;
extern u8 D_007B1EB8[];
}
#ifndef DEF_C_008509B0
#define DEF_C_008509B0
struct C_008509B0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008509B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_008509B0();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D310;
extern u8 D_007B1CD8[];
}
extern "C" void func_00230CC0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new C_008509D0(D_0075D2F0));
    }
    {
        UnkKeyFromAddr k(D_007B1EB8);
        func_0010C250(list, k.v, new C_008509C0(D_0075D300));
    }
    {
        UnkKeyFromAddr k(D_007B1CD8);
        func_0010C250(list, k.v, new C_008509B0(D_0075D310));
    }
}
