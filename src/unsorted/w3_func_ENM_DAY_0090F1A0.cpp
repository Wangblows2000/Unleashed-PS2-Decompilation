/*
 * func_0090F1A0 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x0090F1A0, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_00862240 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_00862240 {
    C_00862240() {}
    virtual ~C_00862240();
};
extern "C" void func_0010C250(void* list, long key, C_00862240* obj);
struct C_00865250 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865250(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865250();
};
struct C_00865240 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865240(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865240();
};
struct C_00865230 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865230(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865230();
};
struct C_00865220 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865220(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865220();
};
struct C_00865210 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865210(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865210();
};
extern "C" {
extern UnkVec3Arr D_0093BFA8;
extern UnkVec3Arr D_0093BFB8;
extern UnkVec3Arr D_0093BFC8;
extern UnkVec3Arr D_0093BFD8;
extern UnkVec3Arr D_0093BFE8;
extern u8 D_0093C338[];
extern u8 D_0093C3B8[];
extern u8 D_0093C408[];
extern u8 D_0093CF78[];
extern u8 D_00943E08[];
}
extern "C" void func_0090F1A0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093CF78);
        func_0010C250(list, k.v, new C_00865250(D_0093BFA8));
    }
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new C_00865240(D_0093BFB8));
    }
    {
        UnkKeyFromAddr k(D_0093C3B8);
        func_0010C250(list, k.v, new C_00865230(D_0093BFC8));
    }
    {
        UnkKeyFromAddr k(D_0093C408);
        func_0010C250(list, k.v, new C_00865220(D_0093BFD8));
    }
    {
        UnkKeyFromAddr k(D_00943E08);
        func_0010C250(list, k.v, new C_00865210(D_0093BFE8));
    }
}
