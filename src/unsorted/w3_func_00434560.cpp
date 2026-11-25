/*
 * func_00434560 -- SLUS_218.46, 0x00434560, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_0084A930 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_0084A930 {
    C_0084A930() {}
    virtual ~C_0084A930();
};
extern "C" void func_0010C250(void* list, long key, C_0084A930* obj);
struct C_008593C0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008593C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008593C0();
};
struct C_008593B0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008593B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008593B0();
};
struct C_008593A0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008593A0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008593A0();
};
struct C_00859390 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00859390(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00859390();
};
extern "C" {
extern UnkVec3Arr D_00764CD0;
extern UnkVec3Arr D_00764CE0;
extern UnkVec3Arr D_00764CF0;
extern UnkVec3Arr D_00764D00;
extern u8 D_007B1E28[];
extern u8 D_007D4A18[];
extern u8 D_007F9B48[];
extern u8 D_007F9B98[];
}
extern "C" void func_00434560(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007D4A18);
        func_0010C250(list, k.v, new C_008593C0(D_00764CD0));
    }
    {
        UnkKeyFromAddr k(D_007B1E28);
        func_0010C250(list, k.v, new C_008593B0(D_00764CE0));
    }
    {
        UnkKeyFromAddr k(D_007F9B48);
        func_0010C250(list, k.v, new C_008593A0(D_00764CF0));
    }
    {
        UnkKeyFromAddr k(D_007F9B98);
        func_0010C250(list, k.v, new C_00859390(D_00764D00));
    }
}
