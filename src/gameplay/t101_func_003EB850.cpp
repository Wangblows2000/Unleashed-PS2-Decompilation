#include "common.h"
struct S {
    u8 f0, f1, f2, f3;
    f32 f4, f8, fC, f10;
};
extern "C" void func_003EB850(S* s, s32 a, s32 b) {
    if (!a && !b) {
        s->f4 += 0.016666668f;
        if (s->f0) {
            if (s->f4 > s->f8) {
                s->f0 = 0;
                s->f1 = 0;
                s->f4 = -s->f8;
            }
        } else {
            if (s->f4 > s->fC) s->f2 = 0;
        }
    } else {
        if (a) {
            if (s->f1 != 1 && s->f2 != 1) {
                f32 r = s->f4 / s->f8;
                s->f10 = r;
                if (r < 0.001f) s->f10 = 0.001f;
                else if (r > 1.0f) s->f10 = 1.0f;
                s->f0 = 1;
                s->f4 = 0.0f;
                s32 z = s->f3 == 0;
                if (z) { s->f1 = 1; s->f2 = 1; }
            }
        }
        if (b) {
            if (s->f1 != 2 && s->f2 != 2) {
                f32 r = s->f4 / s->f8;
                s->f10 = r;
                if (r < 0.001f) s->f10 = 0.001f;
                else if (r > 1.0f) s->f10 = 1.0f;
                s->f0 = 1;
                s->f4 = 0.0f;
                s32 z = s->f3 == 0;
                if (z) { s->f1 = 2; s->f2 = 2; }
            }
        }
    }
}
