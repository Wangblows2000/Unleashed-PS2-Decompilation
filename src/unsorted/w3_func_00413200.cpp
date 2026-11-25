/*
 * func_00413200 -- SLUS_218.46, 0x00413200, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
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
struct C_00858090 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00858090(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00858090();
};
struct C_00858080 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00858080(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00858080();
};
struct C_00858070 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00858070(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00858070();
};
struct C_00858060 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00858060(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00858060();
};
struct C_00858050 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00858050(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00858050();
};
extern "C" {
extern UnkVec3Arr D_00763BB8;
extern UnkVec3Arr D_00763BC8;
extern UnkVec3Arr D_00763BD8;
extern UnkVec3Arr D_00763BE8;
extern UnkVec3Arr D_00763BF8;
extern u8 D_007B1E28[];
extern u8 D_007BDDB8[];
extern u8 D_007BDE08[];
extern u8 D_007D4A18[];
extern u8 D_007F6318[];
}
extern "C" void func_00413200(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007D4A18);
        func_0010C250(list, k.v, new C_00858090(D_00763BB8));
    }
    {
        UnkKeyFromAddr k(D_007B1E28);
        func_0010C250(list, k.v, new C_00858080(D_00763BC8));
    }
    {
        UnkKeyFromAddr k(D_007F6318);
        func_0010C250(list, k.v, new C_00858070(D_00763BD8));
    }
    {
        UnkKeyFromAddr k(D_007BDDB8);
        func_0010C250(list, k.v, new C_00858060(D_00763BE8));
    }
    {
        UnkKeyFromAddr k(D_007BDE08);
        func_0010C250(list, k.v, new C_00858050(D_00763BF8));
    }
}
