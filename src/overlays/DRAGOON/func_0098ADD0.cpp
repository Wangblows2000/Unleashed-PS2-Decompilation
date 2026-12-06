#include "common.h"
struct CVector_DRAGOON {
    f32 x;
    f32 y;
    f32 z;
    CVector_DRAGOON(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_DRAGOON();
};
struct CC_0098ADD0 {
    u8 unk0;
    u8 p1[0xF];
    CVector_DRAGOON unk10;
    CVector_DRAGOON unk20;
    CC_0098ADD0();
};
CC_0098ADD0::CC_0098ADD0() : unk0(0), unk10(0.0f, 1.0f, 0.0f), unk20(0.0f, 0.0f, 0.0f) {}
