#include "common.h"
struct S { char p0[4]; f32 a; f32 b; char p1[4]; u8 flag; char p2[3]; f32 c; f32 d; };
extern "C" f32 func_001EC4E0();
extern "C" void func_001ECAE0(S* s) {
    if (!(s->b < 0.0f)) {
        if (s->b > 0.0f) {
            f32 v = s->b - func_001EC4E0();
            s->b = v;
            if (v <= 0.0f) { s->a = 1.0f; s->b = 0.0f; }
        } else if (s->b == 0.0f) {
            s->a = 1.0f;
            s->b = 0.0f;
        }
    }
    if (s->flag) { s->a = s->c; s->b = s->d; s->flag = 0; }
}
