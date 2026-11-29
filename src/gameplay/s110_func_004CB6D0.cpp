#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" char* D_00872CE8;
class CC_004CB6D0 {
public:
    s32 f0;
    s32 f4;
    char pad8[0x18];
    C_0084A2C0 e0, e1, e2, e3, e4, e5, e6;
    s32 f90, f94, f98, f9C, fA0, fA4, fA8, fAC, fB0, fB4;
    CC_004CB6D0(s32 a);
};
CC_004CB6D0::CC_004CB6D0(s32 a) : f0(a) {
        f94 = -1;
        f9C = 0;
        fA0 = 0;
        fA4 = 0;
        fAC = 0;
        fB0 = 0;
        fB4 = 0;
        f4 = *(s32*)(D_00872CE8 + 0x6F8);
        f90 = -1;
}
