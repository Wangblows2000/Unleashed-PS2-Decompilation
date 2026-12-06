#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct Q4 { f32 x; f32 y; f32 z; f32 w; Q4() {} };
struct X64 { f32 v[16]; };
struct O {
    u8 p0[0x520]; u8 u520[0x10]; Q4 q530;
    u8 p1[0xD50 - 0x540]; u8 uD50[0x10]; f32 uD60; u8 pD64[0xC]; u8 uD70[0x10];
    u8 p2[0x1224 - 0xD80]; s32 u1224;
};
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, void*);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F93C0(void*);
extern "C" void func_001F94D0(void*, f32);
extern "C" Q4 func_001F90B0(void*, const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" Q4 func_001F8840(const Q4&, const Q4&);
extern "C" X64 func_001F8A30(const Q4&);
extern "C" CVector_KEEPER func_001F9C80(const X64&);
extern "C" void func_00984210(O*, u32, s32, s32, f32);
extern "C" CVector_KEEPER func_002791F0(O*);
extern "C" void Vec3_Normalize(CVector_KEEPER*);
extern "C" void func_00997B30(O* s) {
    func_00984210(s, 0x11, 0, 1, 0.2f);
    if (s->u1224 != 1) {
        CVector_KEEPER b = func_00984C20(func_002791F0(s), s->u520);
        Vec3_Normalize(&b);
        Q4 d = func_001F90B0(s->uD70, b, CVector_KEEPER(0.0f, 1.0f, 0.0f));
        s->q530 = func_001F8840(s->q530, d);
        func_00984890(s->uD70, func_001F9C80(func_001F8A30(s->q530)));
    }
}
