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
struct C_0086B580 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B580(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B580();
};
struct C_0086B570 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B570(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B570();
};
struct C_0086B560 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B560(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B560();
};
struct C_0086B550 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B550(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B550();
};
struct C_0086B540 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B540(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B540();
};
struct C_0086B530 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B530(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B530();
};
struct C_0086B520 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B520(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B520();
};
struct C_0086B510 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B510(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B510();
};
struct C_0086B500 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B500(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_0086B500();
};
extern "C" {
extern UnkVec3Arr D_009724B0;
extern UnkVec3Arr D_009724C0;
extern UnkVec3Arr D_009724D0;
extern UnkVec3Arr D_009724E0;
extern UnkVec3Arr D_009724F0;
extern UnkVec3Arr D_00972500;
extern UnkVec3Arr D_00972510;
extern UnkVec3Arr D_00972520;
extern UnkVec3Arr D_00972530;
extern u8 D_009729C8[];
extern u8 D_00972778[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_00972A08[];
extern u8 D_00972A88[];
extern u8 D_00972A48[];
extern u8 D_00972AC8[];
extern u8 D_00972BD8[];
}
extern "C" void func_00966DC0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_0086B580(D_009724B0));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_0086B570(D_009724C0));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_0086B560(D_009724D0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_0086B550(D_009724E0));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new C_0086B540(D_009724F0));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new C_0086B530(D_00972500));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new C_0086B520(D_00972510));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_0086B510(D_00972520));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_0086B500(D_00972530));
    }
}
