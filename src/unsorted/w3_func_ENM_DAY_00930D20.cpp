/*
 * func_00930D20 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x00930D20, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct C_00866020 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00866020(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00866020();
};
struct C_00866010 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00866010(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00866010();
};
struct C_00866000 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00866000(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00866000();
};
struct C_00865FF0 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865FF0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865FF0();
};
extern "C" {
extern UnkVec3Arr D_0093C170;
extern UnkVec3Arr D_0093C180;
extern UnkVec3Arr D_0093C190;
extern UnkVec3Arr D_0093C1A0;
extern u8 D_0093C338[];
extern u8 D_0093C3B8[];
extern u8 D_0093C408[];
extern u8 D_0093CF78[];
}
extern "C" void func_00930D20(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093CF78);
        func_0010C250(list, k.v, new C_00866020(D_0093C170));
    }
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new C_00866010(D_0093C180));
    }
    {
        UnkKeyFromAddr k(D_0093C3B8);
        func_0010C250(list, k.v, new C_00866000(D_0093C190));
    }
    {
        UnkKeyFromAddr k(D_0093C408);
        func_0010C250(list, k.v, new C_00865FF0(D_0093C1A0));
    }
}
