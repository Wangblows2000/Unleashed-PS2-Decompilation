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
struct C_008696B0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008696B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008696B0();
};
struct C_008696A0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_008696A0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_008696A0();
};
struct C_00869690 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869690(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869690();
};
struct C_00869680 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869680(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869680();
};
struct C_00869670 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869670(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869670();
};
struct C_00869660 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869660(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869660();
};
struct C_00869650 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869650(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869650();
};
struct C_00869640 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869640(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869640();
};
struct C_00869630 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869630(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869630();
};
struct C_00869620 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869620(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_00869620();
};
struct C_00869610 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_00869610(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_00869610();
};
extern "C" {
extern UnkVec3Arr D_00972048;
extern UnkVec3Arr D_00972058;
extern UnkVec3Arr D_00972068;
extern UnkVec3Arr D_00972078;
extern UnkVec3Arr D_00972088;
extern UnkVec3Arr D_00972098;
extern UnkVec3Arr D_009720A8;
extern UnkVec3Arr D_009720B8;
extern UnkVec3Arr D_009720C8;
extern UnkVec3Arr D_009720D8;
extern UnkVec3Arr D_009720E8;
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
extern "C" void func_0092FBE0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_008696B0(D_00972048));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_008696A0(D_00972058));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_00869690(D_00972068));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_00869680(D_00972078));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_00869670(D_00972088));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new C_00869660(D_00972098));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new C_00869650(D_009720A8));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new C_00869640(D_009720B8));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new C_00869630(D_009720C8));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_00869620(D_009720D8));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_00869610(D_009720E8));
    }
}
