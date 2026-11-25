/*
 * func_00449D90 -- SLUS_218.46, 0x00449D90, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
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
struct C_00859790 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00859790(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00859790();
};
struct C_00859780 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00859780(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00859780();
};
struct C_00859770 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00859770(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00859770();
};
struct C_00859760 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00859760(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00859760();
};
struct C_00859750 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00859750(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00859750();
};
extern "C" {
extern UnkVec3Arr D_00765430;
extern UnkVec3Arr D_00765440;
extern UnkVec3Arr D_00765450;
extern UnkVec3Arr D_00765460;
extern UnkVec3Arr D_00765470;
extern u8 D_007AD858[];
extern u8 D_007B8438[];
extern u8 D_007BDDB8[];
extern u8 D_007BDE08[];
extern u8 D_007C5168[];
}
extern "C" void func_00449D90(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new C_00859790(D_00765430));
    }
    {
        UnkKeyFromAddr k(D_007BDDB8);
        func_0010C250(list, k.v, new C_00859780(D_00765440));
    }
    {
        UnkKeyFromAddr k(D_007BDE08);
        func_0010C250(list, k.v, new C_00859770(D_00765450));
    }
    {
        UnkKeyFromAddr k(D_007C5168);
        func_0010C250(list, k.v, new C_00859760(D_00765460));
    }
    {
        UnkKeyFromAddr k(D_007AD858);
        func_0010C250(list, k.v, new C_00859750(D_00765470));
    }
}
