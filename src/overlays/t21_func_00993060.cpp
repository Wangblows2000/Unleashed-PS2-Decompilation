#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_0086CB30 {
    C_0086CB30() {}
    virtual ~C_0086CB30();
};
extern "C" void func_0010C250(void* list, long key, C_0086CB30* obj);
struct C_0086CD20 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CD20(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CD20();
};
struct C_0086CD10 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CD10(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086CD10();
};
struct C_0086CD00 : C_0086CB30 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086CD00(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~C_0086CD00();
};
extern "C" {
extern UnkVec3Arr D_009A3458;
extern UnkVec3Arr D_009A3468;
extern UnkVec3Arr D_009A3478;
extern u8 D_009A38E8[];
extern u8 D_009A3958[];
extern u8 D_009A4138[];
}
extern "C" void func_00993060(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009A38E8);
        func_0010C250(list, k.v, new C_0086CD20(D_009A3458));
    }
    {
        UnkKeyFromAddr k(D_009A3958);
        func_0010C250(list, k.v, new C_0086CD10(D_009A3468));
    }
    {
        UnkKeyFromAddr k(D_009A4138);
        func_0010C250(list, k.v, new C_0086CD00(D_009A3478));
    }
}
