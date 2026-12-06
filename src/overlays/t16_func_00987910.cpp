#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    virtual ~CVector_PHOENIX() {}
};
struct V4 { f32 x, y, z, w; };
extern "C" V4 func_001F8AC0(const CVector_PHOENIX& v, s32 ang);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX& a);
extern "C" f32 func_0067B4B8(f32 y, f32 x);
extern "C" f32 func_00278F40(void* s, f32 a);
extern "C" f32 func_00278FB0(void* s, f32 a);
struct T16O7910 { u8 pad[0xCD0]; f32 ucd0; u8 pad2[0xC]; V4 uce0; };
static inline f32 T16Ang(T16O7910* s, const CVector_PHOENIX& v) {
    return func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.3779296875f * func_0067B4B8(v.z, v.x)));
}
extern "C" void func_00987910(T16O7910* s, const CVector_PHOENIX& a, const CVector_PHOENIX& b) {
    CVector_PHOENIX ca(a);
    func_00984190(ca, func_001F93C0(ca));
    CVector_PHOENIX cb(b);
    func_00984190(cb, func_001F93C0(cb));
    f32 a1 = T16Ang(s, ca);
    f32 a2 = T16Ang(s, cb);
    f32 d = func_00278FB0(s, a1 - a2);
    if (d > 0.0f) {
        s->ucd0 += 1.2f;
        if (s->ucd0 > 30.0f) s->ucd0 = 30.0f;
    } else if (d < 0.0f) {
        f32 v = s->ucd0 - 1.2f;
        s->ucd0 = v;
        if (v < -30.0f) s->ucd0 = -30.0f;
    } else {
        f32 dd = 0.0f;
        f32 v = s->ucd0;
        if (v < 0.0f || v > 0.0f) {
            dd = -0.1f * v;
        } else {
            s->ucd0 = 0.0f;
        }
        s->ucd0 = s->ucd0 + dd;
    }
    s->uce0 = func_001F8AC0(CVector_PHOENIX(0.0f, 0.0f, 1.0f), (s32)(182.04443359375f * s->ucd0));
}
