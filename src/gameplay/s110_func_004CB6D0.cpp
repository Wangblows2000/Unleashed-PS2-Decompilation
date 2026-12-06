#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    char pad[0xC];
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
extern "C" char* D_00872CE8;
class CC_CVector_88 {
public:
    s32 f0;
    s32 f4;
    char pad8[0x18];
    CVector e0, e1, e2, e3, e4, e5, e6;
    s32 f90, f94, f98, f9C, fA0, fA4, fA8, fAC, fB0, fB4;
    CC_CVector_88(s32 a);
};
CC_CVector_88::CC_CVector_88(s32 a) : f0(a) {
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
