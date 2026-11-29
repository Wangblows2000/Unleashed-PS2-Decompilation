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
struct C_00868F70 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F70(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F70();
};
struct C_00868F60 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F60(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F60();
};
struct C_00868F50 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F50(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F50();
};
struct C_00868F40 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F40(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F40();
};
struct C_00868F30 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F30(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F30();
};
struct C_00868F20 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F20(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F20();
};
struct C_00868F10 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F10(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F10();
};
struct C_00868F00 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868F00(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868F00();
};
struct C_00868EF0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868EF0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868EF0();
};
struct C_00868EE0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868EE0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_00868EE0();
};
extern "C" {
extern UnkVec3Arr D_00971E70;
extern UnkVec3Arr D_00971E80;
extern UnkVec3Arr D_00971E90;
extern UnkVec3Arr D_00971EA0;
extern UnkVec3Arr D_00971EB0;
extern UnkVec3Arr D_00971EC0;
extern UnkVec3Arr D_00971ED0;
extern UnkVec3Arr D_00971EE0;
extern UnkVec3Arr D_00971EF0;
extern UnkVec3Arr D_00971F00;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972A08[];
extern u8 D_00972A48[];
extern u8 D_00972A88[];
extern u8 D_00972B98[];
extern u8 D_00972BD8[];
}
extern "C" void func_009236E0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_00868F70(D_00971E70));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_00868F60(D_00971E80));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_00868F50(D_00971E90));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_00868F40(D_00971EA0));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new C_00868F30(D_00971EB0));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new C_00868F20(D_00971EC0));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new C_00868F10(D_00971ED0));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new C_00868F00(D_00971EE0));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_00868EF0(D_00971EF0));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_00868EE0(D_00971F00));
    }
}
