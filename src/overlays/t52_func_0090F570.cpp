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
struct C_00868620 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868620(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868620();
};
struct C_00868610 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868610(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868610();
};
struct C_00868600 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868600(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868600();
};
struct C_008685F0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008685F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008685F0();
};
struct C_008685E0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008685E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008685E0();
};
struct C_008685D0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008685D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008685D0();
};
struct C_008685C0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008685C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_008685C0();
};
extern "C" {
extern UnkVec3Arr D_00971CD0;
extern UnkVec3Arr D_00971CE0;
extern UnkVec3Arr D_00971CF0;
extern UnkVec3Arr D_00971D00;
extern UnkVec3Arr D_00971D10;
extern UnkVec3Arr D_00971D20;
extern UnkVec3Arr D_00971D30;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972AC8[];
extern u8 D_00972BD8[];
extern u8 D_00975328[];
}
extern "C" void func_0090F570(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_00868620(D_00971CD0));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_00868610(D_00971CE0));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_00868600(D_00971CF0));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_008685F0(D_00971D00));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_008685E0(D_00971D10));
    }
    {
        UnkKeyFromAddr k(D_00975328);
        func_0010C250(list, k.v, new C_008685D0(D_00971D20));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_008685C0(D_00971D30));
    }
}
