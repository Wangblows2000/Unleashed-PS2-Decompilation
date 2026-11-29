/* t73: ENM_NIGH 0x00928E10, 1484 bytes. Registers twelve message handlers (pointer-to-member records) in a
 * handler list, keyed by message type descriptors. Names TENTATIVE. */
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
struct C_00869300 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869300(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869300();
};
struct C_008692F0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008692F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008692F0();
};
struct C_008692E0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008692E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008692E0();
};
struct C_008692D0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008692D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008692D0();
};
struct C_008692C0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008692C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008692C0();
};
struct C_008692B0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008692B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008692B0();
};
struct C_008692A0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008692A0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008692A0();
};
struct C_00869290 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869290(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869290();
};
struct C_00869280 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869280(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869280();
};
struct C_00869270 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869270(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869270();
};
struct C_00869260 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869260(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869260();
};
struct C_00869250 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869250(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_00869250();
};
extern "C" {
extern UnkVec3Arr D_00971F48;
extern UnkVec3Arr D_00971F58;
extern UnkVec3Arr D_00971F68;
extern UnkVec3Arr D_00971F78;
extern UnkVec3Arr D_00971F88;
extern UnkVec3Arr D_00971F98;
extern UnkVec3Arr D_00971FA8;
extern UnkVec3Arr D_00971FB8;
extern UnkVec3Arr D_00971FC8;
extern UnkVec3Arr D_00971FD8;
extern UnkVec3Arr D_00971FE8;
extern UnkVec3Arr D_00971FF8;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_009728C8[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972A08[];
extern u8 D_00972A48[];
extern u8 D_00972A88[];
extern u8 D_00972AC8[];
extern u8 D_00972B98[];
extern u8 D_00972BD8[];
}
extern "C" void func_00928E10(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_00869300(D_00971F48));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_008692F0(D_00971F58));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_008692E0(D_00971F68));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_008692D0(D_00971F78));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_008692C0(D_00971F88));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new C_008692B0(D_00971F98));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new C_008692A0(D_00971FA8));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new C_00869290(D_00971FB8));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new C_00869280(D_00971FC8));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_00869270(D_00971FD8));
    }
    {
        UnkKeyFromAddr k(D_009728C8);
        func_0010C250(list, k.v, new C_00869260(D_00971FE8));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_00869250(D_00971FF8));
    }
}
