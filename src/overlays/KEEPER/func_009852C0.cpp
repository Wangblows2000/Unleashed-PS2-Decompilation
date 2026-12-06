#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_KEEPER { f32 x, y, z; CVector_KEEPER() { func_001F94C0(this); } CVector_KEEPER(int) {} virtual ~CVector_KEEPER() {} };
struct S { u8 p0[0x520]; u8 u520[0x10]; u8 p1[0xCE8 - 0x530]; s32 wCE8; u8 p2[0x1190 - 0xCEC]; u8 u1190[0xFC]; s32 w128C; u8 p3[4]; s32 w1294; };
extern "C" f32 func_001F94F0(const void*, const void*);
extern "C" CVector_KEEPER func_009849B0(S*);
extern "C" s32 func_009852C0(S* s) {
    s32 r = 0;
    CVector_KEEPER a, b;
    f32 d = func_001F94F0(s->u1190, s->u520);
    if (s->wCE8 == 0xFFE) r = 0xFFE;
    else if (s->w128C != 0) r = 2;
    else {
        if (s->w1294 != 0 && d < 7.0f) r = 3;
        else {
            CVector_KEEPER t = func_009849B0(s);
            if (func_001F94F0(s->u1190, &t) < 9.0f) {
                if (func_001F94F0(s->u520, &t) < 9.0f) r = 5;
            }
        }
    }
    return r;
}
