#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
struct C_0086E170 {
    f32 x, y, z;
    C_0086E170(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0086E170() {}
};
struct E;
struct CC_00997490 {
    u8 raw[0xEA0];
    CC_00997490(E* e, u32 i, const C_0086E170& p, const C_0086E170& d);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CC_009985A0 {
    u8 raw[0xE90];
    CC_009985A0(E* e, const C_0086E170& p);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct S { u8 p0[0x520]; C_0086E170 u520; u8 p1[0xEB4 - 0x530]; E* uEB4; };
extern s32 D_00874438;
extern "C" void func_00996980(S* s) {
    C_0086E170 v[5] = {
        C_0086E170(0.0f, 0.0f, 0.0f),
        C_0086E170(0.0f, 0.0f, 1.75f),
        C_0086E170(0.0f, 0.0f, -1.75f),
        C_0086E170(1.75f, 0.0f, 0.0f),
        C_0086E170(-1.75f, 0.0f, 0.0f),
    };
    D_00874438 = 0;
    for (u32 i = 0; i < 5; i++) {
        new CC_00997490(s->uEB4, i, s->u520, v[i]);
    }
    new CC_009985A0(s->uEB4, s->u520);
}
