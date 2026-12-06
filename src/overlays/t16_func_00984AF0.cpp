#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct V4 { f32 x, y, z, w; };
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX EnemyShotBase_GetTargetPositionRaised(void* s);
extern "C" f32 func_001F94F0(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D00(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX& a);
extern "C" void func_001F94D0(CVector_PHOENIX* v, f32 k);
extern "C" V4 func_001F8E60(const CVector_PHOENIX& a, const CVector_PHOENIX& b, const CVector_PHOENIX& c);
struct T16O4AF0 {
    u8 p0[0x520]; CVector_PHOENIX u520; V4 u530; u8 p1[0x5A0 - 0x540];
    CVector_PHOENIX u5a0; CVector_PHOENIX u5b0; CVector_PHOENIX u5c0; CVector_PHOENIX u5d0;
    u8 p2[0xEA0 - 0x5E0]; CVector_PHOENIX uea0; CVector_PHOENIX ueb0;
};
extern "C" void func_00984AF0(T16O4AF0* s) {
    func_00984190(s->uea0, s->ueb0);
    func_00984190(s->ueb0, EnemyShotBase_GetTargetPositionRaised(s));
    if (func_001F94F0(s->ueb0, s->u520) > 5.0f) {
        func_00984190(s->u5b0, s->u5a0);
        func_00984190(s->u5d0, s->u5c0);
        func_00984190(s->u5c0, func_00984D10(s->ueb0, s->u520));
        func_00984190(s->u5c0, func_001F93C0(s->u5c0));
        func_001F94D0(&s->u5c0, 2.0f);
        func_00984190(s->u5a0, func_00984D00(s->u5c0, s->u5b0));
        func_00984190(s->u5a0, func_001F93C0(s->u5a0));
        func_001F94D0(&s->u5a0, 15.0f);
    }
    {
        const V4& r = func_001F8E60(CVector_PHOENIX(0.0f, -1.0f, 0.0f), s->u5a0, CVector_PHOENIX(0.0f, -1.0f, 0.0f));
        s->u530 = r;
    }
}
