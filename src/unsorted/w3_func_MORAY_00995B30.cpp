/*
 * func_00995B30 -- PS2ROOT/BIN/MORAY.BIN, 0x00995B30, 1000 bytes. Generated from the w3_register_new_vec3_obj pattern (8 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_0086CB30 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_0086CB30 {
    C_0086CB30() {}
    virtual ~C_0086CB30();
};
extern "C" void func_0010C250(void* list, long key, C_0086CB30* obj);
struct C_0086CE20 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CE20(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CE20();
};
struct C_0086CE10 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CE10(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CE10();
};
struct C_0086CE00 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CE00(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CE00();
};
struct C_0086CDF0 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CDF0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CDF0();
};
struct C_0086CDE0 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CDE0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CDE0();
};
struct C_0086CDD0 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CDD0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CDD0();
};
struct C_0086CDC0 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CDC0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CDC0();
};
struct C_0086CDB0 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CDB0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CDB0();
};
extern "C" {
extern UnkVec3Arr D_009A3488;
extern UnkVec3Arr D_009A3498;
extern UnkVec3Arr D_009A34A8;
extern UnkVec3Arr D_009A34B8;
extern UnkVec3Arr D_009A34C8;
extern UnkVec3Arr D_009A34D8;
extern UnkVec3Arr D_009A34E8;
extern UnkVec3Arr D_009A34F8;
extern u8 D_009A38A8[];
extern u8 D_009A38E8[];
extern u8 D_009A3958[];
extern u8 D_009A3998[];
extern u8 D_009A45A8[];
extern u8 D_009A45E8[];
extern u8 D_009A4628[];
extern u8 D_009A4668[];
}
extern "C" void func_00995B30(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009A3998);
        func_0010C250(list, k.v, new C_0086CE20(D_009A3488));
    }
    {
        UnkKeyFromAddr k(D_009A38E8);
        func_0010C250(list, k.v, new C_0086CE10(D_009A3498));
    }
    {
        UnkKeyFromAddr k(D_009A45A8);
        func_0010C250(list, k.v, new C_0086CE00(D_009A34A8));
    }
    {
        UnkKeyFromAddr k(D_009A38A8);
        func_0010C250(list, k.v, new C_0086CDF0(D_009A34B8));
    }
    {
        UnkKeyFromAddr k(D_009A45E8);
        func_0010C250(list, k.v, new C_0086CDE0(D_009A34C8));
    }
    {
        UnkKeyFromAddr k(D_009A4628);
        func_0010C250(list, k.v, new C_0086CDD0(D_009A34D8));
    }
    {
        UnkKeyFromAddr k(D_009A4668);
        func_0010C250(list, k.v, new C_0086CDC0(D_009A34E8));
    }
    {
        UnkKeyFromAddr k(D_009A3958);
        func_0010C250(list, k.v, new C_0086CDB0(D_009A34F8));
    }
}
