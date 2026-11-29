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
struct C_0086B010 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B010(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B010();
};
struct C_0086B000 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086B000(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086B000();
};
struct C_0086AFF0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AFF0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AFF0();
};
struct C_0086AFE0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AFE0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AFE0();
};
struct C_0086AFD0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AFD0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AFD0();
};
struct C_0086AFC0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AFC0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AFC0();
};
struct C_0086AFB0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AFB0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AFB0();
};
struct C_0086AFA0 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AFA0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AFA0();
};
struct C_0086AF90 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AF90(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AF90();
};
struct C_0086AF80 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AF80(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086AF80();
};
struct C_0086AF70 : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086AF70(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_0086AF70();
};
extern "C" {
extern UnkVec3Arr D_009723D0;
extern UnkVec3Arr D_009723E0;
extern UnkVec3Arr D_009723F0;
extern UnkVec3Arr D_00972400;
extern UnkVec3Arr D_00972410;
extern UnkVec3Arr D_00972420;
extern UnkVec3Arr D_00972430;
extern UnkVec3Arr D_00972440;
extern UnkVec3Arr D_00972450;
extern UnkVec3Arr D_00972460;
extern UnkVec3Arr D_00972470;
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
extern "C" void func_0095C6E0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new C_0086B010(D_009723D0));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new C_0086B000(D_009723E0));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new C_0086AFF0(D_009723F0));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new C_0086AFE0(D_00972400));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new C_0086AFD0(D_00972410));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new C_0086AFC0(D_00972420));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new C_0086AFB0(D_00972430));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new C_0086AFA0(D_00972440));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new C_0086AF90(D_00972450));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new C_0086AF80(D_00972460));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new C_0086AF70(D_00972470));
    }
}
