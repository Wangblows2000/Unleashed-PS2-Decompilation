/*
 * func_00906C50 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x00906C50, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct C_00864D80 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00864D80(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00864D80();
};
struct C_00864D70 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00864D70(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00864D70();
};
struct C_00864D60 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00864D60(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00864D60();
};
struct C_00864D50 : C_00862240 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00864D50(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00864D50();
};
extern "C" {
extern UnkVec3Arr D_0093BED8;
extern UnkVec3Arr D_0093BEE8;
extern UnkVec3Arr D_0093BEF8;
extern UnkVec3Arr D_0093BF08;
extern u8 D_0093C338[];
extern u8 D_0093D128[];
extern u8 D_0093EE38[];
extern u8 D_00940CA8[];
}
extern "C" void func_00906C50(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new C_00864D80(D_0093BED8));
    }
    {
        UnkKeyFromAddr k(D_0093D128);
        func_0010C250(list, k.v, new C_00864D70(D_0093BEE8));
    }
    {
        UnkKeyFromAddr k(D_0093EE38);
        func_0010C250(list, k.v, new C_00864D60(D_0093BEF8));
    }
    {
        UnkKeyFromAddr k(D_00940CA8);
        func_0010C250(list, k.v, new C_00864D50(D_0093BF08));
    }
}
