/*
 * func_00986370 -- PS2ROOT/BIN/PHOENIX.BIN, 0x00986370, 880 bytes. Generated from the w3_register_new_vec3_obj pattern (7 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_0086BAC0 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_0086BAC0 {
    C_0086BAC0() {}
    virtual ~C_0086BAC0();
};
extern "C" void func_0010C250(void* list, long key, C_0086BAC0* obj);
struct C_0086BC80 : C_0086BAC0 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC80(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC80();
};
struct C_0086BC70 : C_0086BAC0 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC70(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC70();
};
struct C_0086BC60 : C_0086BAC0 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC60(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC60();
};
struct C_0086BC50 : C_0086BAC0 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC50(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC50();
};
struct C_0086BC40 : C_0086BAC0 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC40(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC40();
};
struct C_0086BC30 : C_0086BAC0 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC30(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC30();
};
struct C_0086BC20 : C_0086BAC0 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC20(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC20();
};
extern "C" {
extern UnkVec3Arr D_0099D140;
extern UnkVec3Arr D_0099D150;
extern UnkVec3Arr D_0099D160;
extern UnkVec3Arr D_0099D170;
extern UnkVec3Arr D_0099D180;
extern UnkVec3Arr D_0099D190;
extern UnkVec3Arr D_0099D1A0;
extern u8 D_0099E088[];
extern u8 D_0099E0F8[];
extern u8 D_0099E678[];
extern u8 D_0099ED88[];
extern u8 D_0099EDC8[];
extern u8 D_0099EE08[];
extern u8 D_0099EE48[];
}
extern "C" void func_00986370(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0099E678);
        func_0010C250(list, k.v, new C_0086BC80(D_0099D140));
    }
    {
        UnkKeyFromAddr k(D_0099E088);
        func_0010C250(list, k.v, new C_0086BC70(D_0099D150));
    }
    {
        UnkKeyFromAddr k(D_0099ED88);
        func_0010C250(list, k.v, new C_0086BC60(D_0099D160));
    }
    {
        UnkKeyFromAddr k(D_0099EDC8);
        func_0010C250(list, k.v, new C_0086BC50(D_0099D170));
    }
    {
        UnkKeyFromAddr k(D_0099EE08);
        func_0010C250(list, k.v, new C_0086BC40(D_0099D180));
    }
    {
        UnkKeyFromAddr k(D_0099EE48);
        func_0010C250(list, k.v, new C_0086BC30(D_0099D190));
    }
    {
        UnkKeyFromAddr k(D_0099E0F8);
        func_0010C250(list, k.v, new C_0086BC20(D_0099D1A0));
    }
}
