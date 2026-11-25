/*
 * func_00983CB0 -- PS2ROOT/BIN/BEETLE.BIN, 0x00983CB0, 760 bytes. Generated from the w3_register_new_vec3_obj pattern (6 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_0086C250 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_0086C250 {
    C_0086C250() {}
    virtual ~C_0086C250();
};
extern "C" void func_0010C250(void* list, long key, C_0086C250* obj);
struct C_0086C240 : C_0086C250 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086C240(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086C240();
};
struct C_0086C230 : C_0086C250 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086C230(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086C230();
};
struct C_0086C220 : C_0086C250 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086C220(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086C220();
};
struct C_0086C210 : C_0086C250 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086C210(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086C210();
};
struct C_0086C200 : C_0086C250 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086C200(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086C200();
};
struct C_0086C1F0 : C_0086C250 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086C1F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086C1F0();
};
extern "C" {
extern UnkVec3Arr D_00997400;
extern UnkVec3Arr D_00997410;
extern UnkVec3Arr D_00997420;
extern UnkVec3Arr D_00997430;
extern UnkVec3Arr D_00997440;
extern UnkVec3Arr D_00997450;
extern u8 D_009976B8[];
extern u8 D_009976F8[];
extern u8 D_00997778[];
extern u8 D_009977C8[];
extern u8 D_00997808[];
extern u8 D_00997848[];
}
extern "C" void func_00983CB0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009976B8);
        func_0010C250(list, k.v, new C_0086C240(D_00997400));
    }
    {
        UnkKeyFromAddr k(D_009976F8);
        func_0010C250(list, k.v, new C_0086C230(D_00997410));
    }
    {
        UnkKeyFromAddr k(D_00997778);
        func_0010C250(list, k.v, new C_0086C220(D_00997420));
    }
    {
        UnkKeyFromAddr k(D_009977C8);
        func_0010C250(list, k.v, new C_0086C210(D_00997430));
    }
    {
        UnkKeyFromAddr k(D_00997808);
        func_0010C250(list, k.v, new C_0086C200(D_00997440));
    }
    {
        UnkKeyFromAddr k(D_00997848);
        func_0010C250(list, k.v, new C_0086C1F0(D_00997450));
    }
}
