/*
 * func_004D7490 -- SLUS_218.46, 0x004D7490, 760 bytes. Generated from the w3_register_new_vec3_obj pattern (6 items):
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
struct C_0085CBB0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085CBB0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085CBB0();
};
struct C_0085CBA0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085CBA0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085CBA0();
};
struct C_0085CB90 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085CB90(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085CB90();
};
struct C_0085CB80 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085CB80(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085CB80();
};
struct C_0085CB70 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085CB70(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085CB70();
};
struct C_0085CB60 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085CB60(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085CB60();
};
extern "C" {
extern UnkVec3Arr D_00767750;
extern UnkVec3Arr D_00767760;
extern UnkVec3Arr D_00767770;
extern UnkVec3Arr D_00767780;
extern UnkVec3Arr D_00767790;
extern UnkVec3Arr D_007677A0;
extern u8 D_007A9938[];
extern u8 D_007B8438[];
extern u8 D_007BC418[];
extern u8 D_007BC508[];
extern u8 D_007BDDB8[];
extern u8 D_007BDE08[];
}
extern "C" void func_004D7490(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new C_0085CBB0(D_00767750));
    }
    {
        UnkKeyFromAddr k(D_007BC418);
        func_0010C250(list, k.v, new C_0085CBA0(D_00767760));
    }
    {
        UnkKeyFromAddr k(D_007BDDB8);
        func_0010C250(list, k.v, new C_0085CB90(D_00767770));
    }
    {
        UnkKeyFromAddr k(D_007BDE08);
        func_0010C250(list, k.v, new C_0085CB80(D_00767780));
    }
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new C_0085CB70(D_00767790));
    }
    {
        UnkKeyFromAddr k(D_007BC508);
        func_0010C250(list, k.v, new C_0085CB60(D_007677A0));
    }
}
