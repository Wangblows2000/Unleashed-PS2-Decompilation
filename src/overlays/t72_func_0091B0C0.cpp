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
struct C_00868B60 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868B60(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868B60();
};
struct C_00868B50 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868B50(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868B50();
};
struct C_00868B40 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868B40(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868B40();
};
struct C_00868B30 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868B30(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868B30();
};
struct C_00868B20 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868B20(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868B20();
};
struct C_00868B10 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868B10(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868B10();
};
struct C_00868B00 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868B00(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868B00();
};
struct C_00868AF0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868AF0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868AF0();
};
struct C_00868AE0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868AE0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868AE0();
};
struct C_00868AD0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868AD0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868AD0();
};
struct C_00868AC0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868AC0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_00868AC0();
};
extern "C" {
extern UnkVec3Arr D_00971D90;
extern UnkVec3Arr D_00971DA0;
extern UnkVec3Arr D_00971DB0;
extern UnkVec3Arr D_00971DC0;
extern UnkVec3Arr D_00971DD0;
extern UnkVec3Arr D_00971DE0;
extern UnkVec3Arr D_00971DF0;
extern UnkVec3Arr D_00971E00;
extern UnkVec3Arr D_00971E10;
extern UnkVec3Arr D_00971E20;
extern UnkVec3Arr D_00971E30;
extern u8 D_00972778[];
extern u8 D_00972888[];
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
extern "C" void func_0091B0C0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_00868B60(D_00971D90));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_00868B50(D_00971DA0));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_00868B40(D_00971DB0));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_00868B30(D_00971DC0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_00868B20(D_00971DD0));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new C_00868B10(D_00971DE0));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new C_00868B00(D_00971DF0));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new C_00868AF0(D_00971E00));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new C_00868AE0(D_00971E10));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_00868AD0(D_00971E20));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_00868AC0(D_00971E30));
    }
}
