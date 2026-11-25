/*
 * func_008E1B80 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x008E1B80, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct C_00862EA0 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00862EA0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00862EA0();
};
struct C_00862E90 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00862E90(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00862E90();
};
struct C_00862E80 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00862E80(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00862E80();
};
struct C_00862E70 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00862E70(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00862E70();
};
extern "C" {
extern UnkVec3Arr D_0093BBB8;
extern UnkVec3Arr D_0093BBC8;
extern UnkVec3Arr D_0093BBD8;
extern UnkVec3Arr D_0093BBE8;
extern u8 D_0093C338[];
extern u8 D_0093C3B8[];
extern u8 D_0093C408[];
extern u8 D_0093CF78[];
}
extern "C" void func_008E1B80(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093CF78);
        func_0010C250(list, k.v, new C_00862EA0(D_0093BBB8));
    }
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new C_00862E90(D_0093BBC8));
    }
    {
        UnkKeyFromAddr k(D_0093C3B8);
        func_0010C250(list, k.v, new C_00862E80(D_0093BBD8));
    }
    {
        UnkKeyFromAddr k(D_0093C408);
        func_0010C250(list, k.v, new C_00862E70(D_0093BBE8));
    }
}
