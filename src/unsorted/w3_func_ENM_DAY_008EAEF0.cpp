/*
 * func_008EAEF0 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x008EAEF0, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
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
struct C_00863580 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00863580(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00863580();
};
struct C_00863570 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00863570(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00863570();
};
struct C_00863560 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00863560(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00863560();
};
struct C_00863550 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00863550(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00863550();
};
struct C_00863540 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00863540(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00863540();
};
extern "C" {
extern UnkVec3Arr D_0093BC60;
extern UnkVec3Arr D_0093BC70;
extern UnkVec3Arr D_0093BC80;
extern UnkVec3Arr D_0093BC90;
extern UnkVec3Arr D_0093BCA0;
extern u8 D_0093C338[];
extern u8 D_0093C3B8[];
extern u8 D_0093C408[];
extern u8 D_0093CF78[];
extern u8 D_0093EE38[];
}
extern "C" void func_008EAEF0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093CF78);
        func_0010C250(list, k.v, new C_00863580(D_0093BC60));
    }
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new C_00863570(D_0093BC70));
    }
    {
        UnkKeyFromAddr k(D_0093EE38);
        func_0010C250(list, k.v, new C_00863560(D_0093BC80));
    }
    {
        UnkKeyFromAddr k(D_0093C3B8);
        func_0010C250(list, k.v, new C_00863550(D_0093BC90));
    }
    {
        UnkKeyFromAddr k(D_0093C408);
        func_0010C250(list, k.v, new C_00863540(D_0093BCA0));
    }
}
