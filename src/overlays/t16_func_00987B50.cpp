#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct V4 { f32 x, y, z, w; };
extern "C" V4 func_001F8AC0(const CVector_PHOENIX& v, s32 ang);
struct T16O7B50 { u8 pad[0xCD0]; f32 ucd0; u8 pad2[0xC]; V4 uce0; };
extern "C" void func_00987B50(T16O7B50* s) {
    f32 d = 0.0f;
    f32 v = s->ucd0;
    if (v < 0.0f || v > 0.0f) {
        d = -0.1f * v;
    } else {
        s->ucd0 = 0.0f;
    }
    s->ucd0 = s->ucd0 + d;
    s->uce0 = func_001F8AC0(CVector_PHOENIX(0.0f, 0.0f, 1.0f), (s32)(182.04443359375f * s->ucd0));
}
