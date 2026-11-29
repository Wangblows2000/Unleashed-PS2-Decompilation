#include "common.h"
struct T62S2F1 { f32 f0; f32 f4; f32 f8; s32 iC; };
extern "C" f32 D_008709B4;
extern "C" s32 func_002F1720(T62S2F1* s, s32 flag) {
    s->f0 += D_008709B4;
    if (flag) {
        s32 r = 0;
        if (s->iC == 0) {
            r = 1;
            s->iC = 1;
            s->f0 = 0.0f;
        }
        s->f4 += D_008709B4;
        s->f8 = 0.0f;
        if (!(s->f4 < 1.0f)) {
            s->iC = 0;
            s->f4 = 0.0f;
        }
        return r;
    }
    s->f8 += D_008709B4;
    if (!(s->f8 < 0.1f)) {
        s->iC = 0;
        s->f4 = 0.0f;
    }
    return 0;
}
