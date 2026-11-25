/*
 * func_00473620 -- SLUS_218.46, 0x00473620, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct C_0085A4B0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085A4B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085A4B0();
};
struct C_0085A4A0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085A4A0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085A4A0();
};
struct C_0085A490 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085A490(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085A490();
};
struct C_0085A480 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085A480(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085A480();
};
extern "C" {
extern UnkVec3Arr D_007662D0;
extern UnkVec3Arr D_007662E0;
extern UnkVec3Arr D_007662F0;
extern UnkVec3Arr D_00766300;
extern u8 D_007A9938[];
extern u8 D_007B73F8[];
extern u8 D_007B8438[];
extern u8 D_007C79F8[];
}
extern "C" void func_00473620(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new C_0085A4B0(D_007662D0));
    }
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new C_0085A4A0(D_007662E0));
    }
    {
        UnkKeyFromAddr k(D_007C79F8);
        func_0010C250(list, k.v, new C_0085A490(D_007662F0));
    }
    {
        UnkKeyFromAddr k(D_007B73F8);
        func_0010C250(list, k.v, new C_0085A480(D_00766300));
    }
}
