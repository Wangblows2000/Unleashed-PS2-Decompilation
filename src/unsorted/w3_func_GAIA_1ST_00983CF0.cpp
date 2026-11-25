/*
 * func_00983CF0 -- PS2ROOT/BIN/GAIA_1ST.BIN, 0x00983CF0, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_0086F800 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_0086F800 {
    C_0086F800() {}
    virtual ~C_0086F800();
};
extern "C" void func_0010C250(void* list, long key, C_0086F800* obj);
struct C_0086F7F0 : C_0086F800 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086F7F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086F7F0();
};
struct C_0086F7E0 : C_0086F800 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086F7E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086F7E0();
};
struct C_0086F7D0 : C_0086F800 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086F7D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086F7D0();
};
struct C_0086F7C0 : C_0086F800 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086F7C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086F7C0();
};
extern "C" {
extern UnkVec3Arr D_0098DD80;
extern UnkVec3Arr D_0098DD90;
extern UnkVec3Arr D_0098DDA0;
extern UnkVec3Arr D_0098DDB0;
extern u8 D_0098E138[];
extern u8 D_0098E178[];
extern u8 D_0098E1E8[];
extern u8 D_0098E228[];
}
extern "C" void func_00983CF0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0098E138);
        func_0010C250(list, k.v, new C_0086F7F0(D_0098DD80));
    }
    {
        UnkKeyFromAddr k(D_0098E178);
        func_0010C250(list, k.v, new C_0086F7E0(D_0098DD90));
    }
    {
        UnkKeyFromAddr k(D_0098E1E8);
        func_0010C250(list, k.v, new C_0086F7D0(D_0098DDA0));
    }
    {
        UnkKeyFromAddr k(D_0098E228);
        func_0010C250(list, k.v, new C_0086F7C0(D_0098DDB0));
    }
}
