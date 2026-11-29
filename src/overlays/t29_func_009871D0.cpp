#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
struct C_0086C1D8 {
    f32 x, y, z;
    C_0086C1D8() { func_001F94C0(this); }
    C_0086C1D8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0086C1D8(const C_0086C1D8& o) { func_001F9760(this, &o); }
    virtual ~C_0086C1D8() {}
    virtual void unk_v1();
};
struct Q { u8 b[0x40]; };
extern u8 D_009979C0[];
extern u8 D_009979D0[];
extern u8 D_009979E0[];
extern u8 D_009979F0[];
extern u8 D_00997A00[];
extern u8 D_00997A10[];
extern u8 D_00997A20[];
extern u8 D_00997A30[];
extern u8 D_00997A40[];
extern u8 D_00997A50[];
extern u8 D_00997A60[];
extern u8 D_00997A70[];
extern u8 D_00997A80[];
extern u8 D_00997A90[];
extern u8 D_00997AA0[];
extern "C" C_0086C1D8 D_00997620;
struct E;
struct O { u8 u0[0x4D0]; u8 u4D0[0xC4]; void* u594; u8 p1[0xA4C - 0x598]; E* uA4C[14]; };
struct CC_009944C0 {
    char pad[0x850];
    CC_009944C0(O*, C_0086C1D8, C_0086C1D8, s32, s32);
};
extern "C" void func_0039CCF0(void*, void*, Q*, void*);
extern "C" C_0086C1D8 func_001F9D00(const Q&);
extern "C" C_0086C1D8 func_00984AF0(C_0086C1D8*, const C_0086C1D8&);
extern "C" void func_001F9D70(Q*, C_0086C1D8*);
extern "C" void func_001F94E0(C_0086C1D8*, Q*);
extern "C" void func_009871D0(O* s, s32 a) {
    s32 i = 0;
    goto test;
body:
    if (s->uA4C[i] == 0) {
        void* tbl[14] = { D_009979C0, D_009979D0, D_009979E0, D_009979F0, D_00997A00, D_00997A10, D_00997A20, D_00997A30, D_00997A40, D_00997A50, D_00997A60, D_00997A70, D_00997A80, D_00997A90 };
        Q m;
        C_0086C1D8 v0(0.0f, 0.0f, 0.0f);
        C_0086C1D8 v1;
        C_0086C1D8 v2(D_00997620);
        func_0039CCF0(s->u594, tbl[i], &m, s->u4D0);
        func_00984AF0(&v1, func_001F9D00(m));
        func_0039CCF0(s->u594, D_00997AA0, &m, s->u4D0);
        func_001F9D70(&m, &v0);
        func_001F94E0(&v2, &m);
        s->uA4C[i] = (E*)new CC_009944C0(s, v1, v2, a, i);
        return;
    }
    i++;
test:
    if (i < 14) goto body;
}
