#include "common.h"
struct CVector_PHOENIX { f32 x, y, z; CVector_PHOENIX() {} virtual ~CVector_PHOENIX() {} };
struct S { u8 p0[0x520]; u8 u520[0x10]; u8 p1[0xA60 - 0x530]; f32 fA60; f32 fA64; u8 p2[0xAE0 - 0xA68]; u8 uAE0[0x10]; };
extern f32 D_008705D8;
extern "C" CVector_PHOENIX func_00984D10(const void*, const void*);
extern "C" u8 func_00988B50(S* s) {
    CVector_PHOENIX t = func_00984D10(s->u520, s->uAE0);
    if (t.y < 0.0f) {
        s->fA60 = s->fA60 + D_008705D8;
    } else if (t.y > 0.0f) {
        s->fA60 = s->fA60 + 1.5f;
    } else {
        s->fA60 = s->fA60 + 1.0f;
    }
    if (s->fA60 > s->fA64) {
        s->fA60 = s->fA64;
        return 1;
    }
    return 0;
}
