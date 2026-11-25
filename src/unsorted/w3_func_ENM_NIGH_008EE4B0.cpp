/*
 * func_008EE4B0 -- PS2ROOT/BIN/ENM_NIGH.BIN, 0x008EE4B0, 1000 bytes. Generated from the w3_register_new_vec3_obj pattern (8 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_00866670 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_00866670 {
    C_00866670() {}
    virtual ~C_00866670();
};
extern "C" void func_0010C250(void* list, long key, C_00866670* obj);
struct C_00867420 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867420(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867420();
};
struct C_00867410 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867410(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867410();
};
struct C_00867400 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867400(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867400();
};
struct C_008673F0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008673F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008673F0();
};
struct C_008673E0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008673E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008673E0();
};
struct C_008673D0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008673D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008673D0();
};
struct C_008673C0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008673C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008673C0();
};
struct C_008673B0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008673B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008673B0();
};
extern "C" {
extern UnkVec3Arr D_00971A60;
extern UnkVec3Arr D_00971A70;
extern UnkVec3Arr D_00971A80;
extern UnkVec3Arr D_00971A90;
extern UnkVec3Arr D_00971AA0;
extern UnkVec3Arr D_00971AB0;
extern UnkVec3Arr D_00971AC0;
extern UnkVec3Arr D_00971AD0;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_009728C8[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972AC8[];
extern u8 D_00972B98[];
}
extern "C" void func_008EE4B0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_00867420(D_00971A60));
    }
    {
        UnkKeyFromAddr k(D_009728C8);
        func_0010C250(list, k.v, new C_00867410(D_00971A70));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_00867400(D_00971A80));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_008673F0(D_00971A90));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_008673E0(D_00971AA0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_008673D0(D_00971AB0));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new C_008673C0(D_00971AC0));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_008673B0(D_00971AD0));
    }
}
