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
struct C_00867970 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867970(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867970();
};
struct C_00867960 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867960(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867960();
};
struct C_00867950 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867950(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867950();
};
struct C_00867940 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867940(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867940();
};
struct C_00867930 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867930(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_00867930();
};
struct C_00867920 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867920(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867920();
};
struct C_00867910 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867910(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867910();
};
struct C_00867900 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00867900(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00867900();
};
extern "C" {
extern UnkVec3Arr D_00971B08;
extern UnkVec3Arr D_00971B18;
extern UnkVec3Arr D_00971B28;
extern UnkVec3Arr D_00971B38;
extern UnkVec3Arr D_00971B48;
extern UnkVec3Arr D_00971B58;
extern UnkVec3Arr D_00971B68;
extern UnkVec3Arr D_00971B78;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_009728C8[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972AC8[];
extern u8 D_00974A38[];
extern u8 D_00974A78[];
}
extern "C" void func_008F9AF0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_00867970(D_00971B08));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_00867960(D_00971B18));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_00867950(D_00971B28));
    }
    {
        UnkKeyFromAddr k(D_00974A38);
        func_0010C250(list, k.v, new C_00867940(D_00971B38));
    }
    {
        UnkKeyFromAddr k(D_00974A78);
        func_0010C250(list, k.v, new C_00867930(D_00971B48));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_00867920(D_00971B58));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_00867910(D_00971B68));
    }
    {
        UnkKeyFromAddr k(D_009728C8);
        func_0010C250(list, k.v, new C_00867900(D_00971B78));
    }
}
