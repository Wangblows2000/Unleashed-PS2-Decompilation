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
struct C_00868150 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868150(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868150();
};
struct C_00868140 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868140(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868140();
};
struct C_00868130 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868130(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868130();
};
struct C_00868120 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868120(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00868120();
};
struct C_00868110 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00868110(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_00868110();
};
extern "C" {
extern UnkVec3Arr D_00971C38;
extern UnkVec3Arr D_00971C48;
extern UnkVec3Arr D_00971C58;
extern UnkVec3Arr D_00971C68;
extern UnkVec3Arr D_00971C78;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_009729C8[];
extern u8 D_00972AC8[];
extern u8 D_00972BD8[];
}
extern "C" void func_00907790(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_00868150(D_00971C38));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_00868140(D_00971C48));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_00868130(D_00971C58));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_00868120(D_00971C68));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_00868110(D_00971C78));
    }
}
