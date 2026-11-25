/*
 * func_0037BC60 -- SLUS_218.46, 0x0037BC60, 1240 bytes. Generated from the w3_register_new_vec3_obj pattern (10 items):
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
struct C_00855330 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00855330(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00855330();
};
struct C_00855320 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00855320(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00855320();
};
struct C_00855310 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00855310(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00855310();
};
struct C_00855300 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00855300(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00855300();
};
struct C_008552F0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008552F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008552F0();
};
struct C_008552E0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008552E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008552E0();
};
struct C_008552D0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008552D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008552D0();
};
struct C_008552C0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008552C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008552C0();
};
struct C_008552B0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008552B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008552B0();
};
struct C_008552A0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008552A0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008552A0();
};
extern "C" {
extern UnkVec3Arr D_00761000;
extern UnkVec3Arr D_00761010;
extern UnkVec3Arr D_00761020;
extern UnkVec3Arr D_00761030;
extern UnkVec3Arr D_00761040;
extern UnkVec3Arr D_00761050;
extern UnkVec3Arr D_00761060;
extern UnkVec3Arr D_00761070;
extern UnkVec3Arr D_00761080;
extern UnkVec3Arr D_00761090;
extern u8 D_007A9938[];
extern u8 D_007AD858[];
extern u8 D_007B8438[];
extern u8 D_007C79F8[];
extern u8 D_007C9E98[];
extern u8 D_007CAAE8[];
extern u8 D_007D3828[];
extern u8 D_007D38C8[];
extern u8 D_007D3A08[];
extern u8 D_007ECDF8[];
}
extern "C" void func_0037BC60(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007AD858);
        func_0010C250(list, k.v, new C_00855330(D_00761000));
    }
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new C_00855320(D_00761010));
    }
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new C_00855310(D_00761020));
    }
    {
        UnkKeyFromAddr k(D_007CAAE8);
        func_0010C250(list, k.v, new C_00855300(D_00761030));
    }
    {
        UnkKeyFromAddr k(D_007D3A08);
        func_0010C250(list, k.v, new C_008552F0(D_00761040));
    }
    {
        UnkKeyFromAddr k(D_007D3828);
        func_0010C250(list, k.v, new C_008552E0(D_00761050));
    }
    {
        UnkKeyFromAddr k(D_007D38C8);
        func_0010C250(list, k.v, new C_008552D0(D_00761060));
    }
    {
        UnkKeyFromAddr k(D_007C79F8);
        func_0010C250(list, k.v, new C_008552C0(D_00761070));
    }
    {
        UnkKeyFromAddr k(D_007C9E98);
        func_0010C250(list, k.v, new C_008552B0(D_00761080));
    }
    {
        UnkKeyFromAddr k(D_007ECDF8);
        func_0010C250(list, k.v, new C_008552A0(D_00761090));
    }
}
