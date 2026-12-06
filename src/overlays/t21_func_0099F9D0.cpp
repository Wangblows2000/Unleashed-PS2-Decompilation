#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct Q { f32 x, y, z, w; };
struct CC_00995970 { Q q; CVector_MORAY a; CVector_MORAY b; CC_00995970(); };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_00995F20 {
    u8 pad[0x270];
    CC_00995F20(CC_00995970*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" s32 func_00680488();
extern "C" void func_001FA2C0(M*, s32);
extern "C" Q func_001F8B90(const M*);
extern "C" CVector_MORAY func_001F9D00(const M*);
extern "C" CVector_MORAY func_001F9CF0(const M*);
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" CVector_MORAY func_00987970(const CVector_MORAY*, f32);
extern "C" CVector_MORAY func_00987960(const CVector_MORAY*, const CVector_MORAY*);
extern "C" CC_00995F20* func_0099F9D0(void* self, M* s) {
    CC_00995970 p;
    M rot;
    func_001FA2C0(&rot, (s32)(182.04443359375f * (f32)(func_00680488() % 360)));
    f32 a = (f32)(func_00680488() % 20 - 10) / 10.0f;
    func_00680488();
    f32 b = (f32)(func_00680488() % 20 - 10) / 10.0f;
    p.q = func_001F8B90(&rot);
    func_00984220(&p.a, &func_001F9D00(s));
    func_00984220(&p.b, &func_00987960(&func_00987970(&func_001F9CF0(s), 13.0f), &CVector_MORAY(a, 0.0f, b)));
    return new CC_00995F20(&p);
}
