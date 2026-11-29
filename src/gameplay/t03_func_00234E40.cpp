#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct Sub_00234E40 { char pad[0x10]; C_0084A2C0 v; };
class O_00234E40 {
public:
    s32 f0; s32 f4; s32 f8; s32 fC;
    Sub_00234E40 s;
    char pad[0x40];
    C_0084A2C0 w;
    O_00234E40(s32 a);
};
O_00234E40::O_00234E40(s32 a) : f0(a), f4(0), f8(0) {}
