#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
struct CVector_DRAGOON {
    f32 x, y, z;
    CVector_DRAGOON(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_DRAGOON() {}
};
struct E;
struct CC_00997490 {
    u8 raw[0xEA0];
    CC_00997490(E* e, u32 i, const CVector_DRAGOON& p, const CVector_DRAGOON& d);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CC_009985A0 {
    u8 raw[0xE90];
    CC_009985A0(E* e, const CVector_DRAGOON& p);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct S { u8 p0[0x520]; CVector_DRAGOON u520; u8 p1[0xEB4 - 0x530]; E* uEB4; };
extern s32 D_00874438;
extern "C" void func_00996980(S* s) {
    CVector_DRAGOON v[5] = {
        CVector_DRAGOON(0.0f, 0.0f, 0.0f),
        CVector_DRAGOON(0.0f, 0.0f, 1.75f),
        CVector_DRAGOON(0.0f, 0.0f, -1.75f),
        CVector_DRAGOON(1.75f, 0.0f, 0.0f),
        CVector_DRAGOON(-1.75f, 0.0f, 0.0f),
    };
    D_00874438 = 0;
    for (u32 i = 0; i < 5; i++) {
        new CC_00997490(s->uEB4, i, s->u520, v[i]);
    }
    new CC_009985A0(s->uEB4, s->u520);
}
