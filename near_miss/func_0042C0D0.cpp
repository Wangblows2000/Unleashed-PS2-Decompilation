// near miss: 46/57, slt $at vs slt v1, c.lt vs c.le, addu order
#include "common.h"
struct Key_0042C0D0 {
    f32 v0;
    f32 v1;
    f32 dur;
    s32 val;
};
struct S_0042C0D0 {
    f32 value;
    s32 ival;
    u8 active;
    char pad9[3];
    Key_0042C0D0* keys;
    s32 n;
    s32 idx;
    f32 t;
};
extern "C" void func_0042C0D0(S_0042C0D0* s, f32 dt) {
    if (s->active) {
        s->t += dt;
        Key_0042C0D0* k = s->idx + s->keys;
        if (s->t > k->dur) {
            s->t = 0.0f;
            s32 i = s->idx + 1;
            s->idx = i;
            if (!(i < s->n)) {
                s->value = s->keys[s->n - 1].v1;
                s->ival = s->keys[s->n - 1].val;
                s->active = 0;
            } else {
                s->value = s->keys[i].v0;
                s->ival = s->keys[s->idx].val;
            }
        } else {
            s->value = k->v0 + s->t * ((k->v1 - k->v0) / k->dur);
        }
    }
}
