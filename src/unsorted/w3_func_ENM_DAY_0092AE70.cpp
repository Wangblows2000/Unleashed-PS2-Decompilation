/*
 * func_0092AE70 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x0092AE70, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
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
struct C_00865BF0 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865BF0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865BF0();
};
struct C_00865BE0 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865BE0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865BE0();
};
struct C_00865BD0 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865BD0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865BD0();
};
struct C_00865BC0 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865BC0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865BC0();
};
struct C_00865BB0 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00865BB0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00865BB0();
};
extern "C" {
extern UnkVec3Arr D_0093C100;
extern UnkVec3Arr D_0093C110;
extern UnkVec3Arr D_0093C120;
extern UnkVec3Arr D_0093C130;
extern UnkVec3Arr D_0093C140;
extern u8 D_0093C338[];
extern u8 D_0093C3B8[];
extern u8 D_0093C408[];
extern u8 D_0093CF78[];
extern u8 D_0093D128[];
}
extern "C" void func_0092AE70(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093CF78);
        func_0010C250(list, k.v, new C_00865BF0(D_0093C100));
    }
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new C_00865BE0(D_0093C110));
    }
    {
        UnkKeyFromAddr k(D_0093D128);
        func_0010C250(list, k.v, new C_00865BD0(D_0093C120));
    }
    {
        UnkKeyFromAddr k(D_0093C3B8);
        func_0010C250(list, k.v, new C_00865BC0(D_0093C130));
    }
    {
        UnkKeyFromAddr k(D_0093C408);
        func_0010C250(list, k.v, new C_00865BB0(D_0093C140));
    }
}
