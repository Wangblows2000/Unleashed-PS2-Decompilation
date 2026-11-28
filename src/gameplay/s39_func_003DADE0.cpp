#include "common.h"
struct O { char p0[0x1A8]; f32 f1A8; char p1AC[0x9C]; char b248; char b249; char p24A[0x26]; f32 f270; };
extern "C" void func_003DB040(O*, int);
extern "C" void func_003DADE0(O* s, f32 dt) {
    if (!(s->f1A8 < 0.0f)) {
        func_003DB040(s, 3);
        s->f270 = s->f270 + dt;
        if (!(s->f270 < s->f1A8)) {
            func_003DB040(s, 0);
            s->b248 = 2;
            s->b249 = 0;
        }
    }
}
