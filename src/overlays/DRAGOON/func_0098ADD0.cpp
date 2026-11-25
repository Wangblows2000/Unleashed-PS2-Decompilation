#include "common.h"
struct C_0086E170 {
    f32 x;
    f32 y;
    f32 z;
    C_0086E170(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0086E170();
};
struct CC_0098ADD0 {
    u8 unk0;
    u8 p1[0xF];
    C_0086E170 unk10;
    C_0086E170 unk20;
    CC_0098ADD0();
};
CC_0098ADD0::CC_0098ADD0() : unk0(0), unk10(0.0f, 1.0f, 0.0f), unk20(0.0f, 0.0f, 0.0f) {}
