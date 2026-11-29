#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct Z { s32 v[3]; Z() { s32* p = v; for (u32 i = 0; i < 3; i++) p[i] = 0; } };
class UnkObj_002F6EB0 {
public:
    s32 a0, a4, a8;
    f32 aC;
    char pad10[8];
    s32 a18, a1C, a20, a24, a28, a2C;
    Z z;
    char pad3C[0x80 - 0x3C];
    C_0084A2C0 v;
    UnkObj_002F6EB0();
};
UnkObj_002F6EB0::UnkObj_002F6EB0() {
    a0 = -1;
    a4 = -1;
    a1C = 0;
    a28 = 0;
    a2C = 0;
    a20 = 0;
    a18 = 4;
    aC = 0.29999998f;
    a8 = 0;
    a24 = 0;
}
