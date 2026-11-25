/*
 * func_0093EA00 -- PS2ROOT/BIN/ENM_NIGH.BIN, 0x0093EA00, 1360 bytes. Generated from the w3_register_new_vec3_obj pattern (11 items):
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
struct C_0086A110 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A110(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A110();
};
struct C_0086A100 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A100(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A100();
};
struct C_0086A0F0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A0F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A0F0();
};
struct C_0086A0E0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A0E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A0E0();
};
struct C_0086A0D0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A0D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A0D0();
};
struct C_0086A0C0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A0C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A0C0();
};
struct C_0086A0B0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A0B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A0B0();
};
struct C_0086A0A0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A0A0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A0A0();
};
struct C_0086A090 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A090(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A090();
};
struct C_0086A080 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A080(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A080();
};
struct C_0086A070 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086A070(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086A070();
};
extern "C" {
extern UnkVec3Arr D_009722A0;
extern UnkVec3Arr D_009722B0;
extern UnkVec3Arr D_009722C0;
extern UnkVec3Arr D_009722D0;
extern UnkVec3Arr D_009722E0;
extern UnkVec3Arr D_009722F0;
extern UnkVec3Arr D_00972300;
extern UnkVec3Arr D_00972310;
extern UnkVec3Arr D_00972320;
extern UnkVec3Arr D_00972330;
extern UnkVec3Arr D_00972340;
extern u8 D_00972778[];
extern u8 D_009727F8[];
extern u8 D_00972848[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972A08[];
extern u8 D_00972A48[];
extern u8 D_00972A88[];
extern u8 D_00972B18[];
extern u8 D_00972BD8[];
}
extern "C" void func_0093EA00(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_0086A110(D_009722A0));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_0086A100(D_009722B0));
    }
    {
        UnkKeyFromAddr k(D_00972B18);
        func_0010C250(list, k.v, new C_0086A0F0(D_009722C0));
    }
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_0086A0E0(D_009722D0));
    }
    {
        UnkKeyFromAddr k(D_009727F8);
        func_0010C250(list, k.v, new C_0086A0D0(D_009722E0));
    }
    {
        UnkKeyFromAddr k(D_00972848);
        func_0010C250(list, k.v, new C_0086A0C0(D_009722F0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_0086A0B0(D_00972300));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new C_0086A0A0(D_00972310));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new C_0086A090(D_00972320));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new C_0086A080(D_00972330));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_0086A070(D_00972340));
    }
}
