/*
 * func_004CE9B0 -- SLUS_218.46, 0x004CE9B0, 1720 bytes. Generated from the w3_register_new_vec3_obj pattern (14 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from C_0084A930 (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_0084A930 {
    C_0084A930() {}
    virtual ~C_0084A930();
};
extern "C" void func_0010C250(void* list, long key, C_0084A930* obj);
struct C_0085C820 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C820(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C820();
};
struct C_0085C810 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C810(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C810();
};
struct C_0085C800 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C800(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C800();
};
struct C_0085C7F0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C7F0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C7F0();
};
struct C_0085C7E0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C7E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C7E0();
};
struct C_0085C7D0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C7D0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C7D0();
};
struct C_0085C7C0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C7C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C7C0();
};
struct C_0085C7B0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C7B0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C7B0();
};
struct C_0085C7A0 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C7A0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C7A0();
};
struct C_0085C790 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C790(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C790();
};
struct C_0085C780 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C780(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C780();
};
struct C_0085C770 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C770(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C770();
};
struct C_0085C760 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C760(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C760();
};
struct C_0085C750 : C_0084A930 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0085C750(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0085C750();
};
extern "C" {
extern UnkVec3Arr D_007674A0;
extern UnkVec3Arr D_007674B0;
extern UnkVec3Arr D_007674C0;
extern UnkVec3Arr D_007674D0;
extern UnkVec3Arr D_007674E0;
extern UnkVec3Arr D_007674F0;
extern UnkVec3Arr D_00767500;
extern UnkVec3Arr D_00767510;
extern UnkVec3Arr D_00767520;
extern UnkVec3Arr D_00767530;
extern UnkVec3Arr D_00767540;
extern UnkVec3Arr D_00767550;
extern UnkVec3Arr D_00767560;
extern UnkVec3Arr D_00767570;
extern u8 D_007A7418[];
extern u8 D_007A7458[];
extern u8 D_007A9CD8[];
extern u8 D_007AD858[];
extern u8 D_007AD898[];
extern u8 D_007AF5C8[];
extern u8 D_007B8098[];
extern u8 D_007B8438[];
extern u8 D_007C5168[];
extern u8 D_007CAAE8[];
extern u8 D_007D3828[];
extern u8 D_007D38C8[];
extern u8 D_007D3A08[];
extern u8 D_007F8AA8[];
}
extern "C" void func_004CE9B0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007A9CD8);
        func_0010C250(list, k.v, new C_0085C820(D_007674A0));
    }
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new C_0085C810(D_007674B0));
    }
    {
        UnkKeyFromAddr k(D_007CAAE8);
        func_0010C250(list, k.v, new C_0085C800(D_007674C0));
    }
    {
        UnkKeyFromAddr k(D_007B8098);
        func_0010C250(list, k.v, new C_0085C7F0(D_007674D0));
    }
    {
        UnkKeyFromAddr k(D_007AD858);
        func_0010C250(list, k.v, new C_0085C7E0(D_007674E0));
    }
    {
        UnkKeyFromAddr k(D_007A7458);
        func_0010C250(list, k.v, new C_0085C7D0(D_007674F0));
    }
    {
        UnkKeyFromAddr k(D_007AD898);
        func_0010C250(list, k.v, new C_0085C7C0(D_00767500));
    }
    {
        UnkKeyFromAddr k(D_007A7418);
        func_0010C250(list, k.v, new C_0085C7B0(D_00767510));
    }
    {
        UnkKeyFromAddr k(D_007D3A08);
        func_0010C250(list, k.v, new C_0085C7A0(D_00767520));
    }
    {
        UnkKeyFromAddr k(D_007D38C8);
        func_0010C250(list, k.v, new C_0085C790(D_00767530));
    }
    {
        UnkKeyFromAddr k(D_007D3828);
        func_0010C250(list, k.v, new C_0085C780(D_00767540));
    }
    {
        UnkKeyFromAddr k(D_007AF5C8);
        func_0010C250(list, k.v, new C_0085C770(D_00767550));
    }
    {
        UnkKeyFromAddr k(D_007F8AA8);
        func_0010C250(list, k.v, new C_0085C760(D_00767560));
    }
    {
        UnkKeyFromAddr k(D_007C5168);
        func_0010C250(list, k.v, new C_0085C750(D_00767570));
    }
}
