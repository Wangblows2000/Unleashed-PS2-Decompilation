/*
 * func_00983CF0 -- PS2ROOT/BIN/MORAY.BIN, 0x00983CF0, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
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
struct C_0086CB20 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CB20(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CB20();
};
struct C_0086CB10 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CB10(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CB10();
};
struct C_0086CB00 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CB00(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CB00();
};
struct C_0086CAF0 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CAF0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CAF0();
};
struct C_0086CAE0 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CAE0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CAE0();
};
extern "C" {
extern UnkVec3Arr D_009A3100;
extern UnkVec3Arr D_009A3110;
extern UnkVec3Arr D_009A3120;
extern UnkVec3Arr D_009A3130;
extern UnkVec3Arr D_009A3140;
extern u8 D_009A38A8[];
extern u8 D_009A38E8[];
extern u8 D_009A3958[];
extern u8 D_009A3998[];
extern u8 D_009A39E8[];
}
extern "C" void func_00983CF0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009A38A8);
        func_0010C250(list, k.v, new C_0086CB20(D_009A3100));
    }
    {
        UnkKeyFromAddr k(D_009A38E8);
        func_0010C250(list, k.v, new C_0086CB10(D_009A3110));
    }
    {
        UnkKeyFromAddr k(D_009A3958);
        func_0010C250(list, k.v, new C_0086CB00(D_009A3120));
    }
    {
        UnkKeyFromAddr k(D_009A3998);
        func_0010C250(list, k.v, new C_0086CAF0(D_009A3130));
    }
    {
        UnkKeyFromAddr k(D_009A39E8);
        func_0010C250(list, k.v, new C_0086CAE0(D_009A3140));
    }
}
