#include "common.h"
struct It { f32 pad[2]; f32 f; };
struct E { It* p; int q; };
struct S { char pad[8]; E* arr; int pad2; int idx; f32 t; char pad3[0xC]; u8 b; };
extern "C" void func_00406FB0(S* s, f32 dt) {
    if (s->idx >= 0) {
        f32 lim = s->arr[s->idx].p->f - 1.0f;
        if (lim < 0.0f) lim = 0.0f;
        if (lim != 0.0f) {
            f32 t = s->t + dt;
            s->t = t;
            if (lim < t) {
                if (s->b == 1) s->t = t - lim;
                else s->t = lim;
            }
        }
    }
}
