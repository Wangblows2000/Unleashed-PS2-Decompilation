#include "common.h"
struct K3881D0 { f32 v; f32 t; f32 end; s32 type; char pad[0x90 - 0x10]; };
struct S3881D0 { u8 on; char pad[0x43]; K3881D0* keys; s32 n; };
extern "C" void func_003883F0(S3881D0* s, s32 i, f32 t);
extern "C" void func_003886D0(S3881D0* s, s32 i, f32 t);
extern "C" void func_00388A00(S3881D0* s, s32 i, f32 t);
extern "C" void func_003881D0(S3881D0* s, f32 t) {
    if (s->on) {
        f32 lt = 0.0f;
        s32 i = 0;
        if (t <= lt) {
            i = 0;
        } else if (s->keys[s->n - 1].end <= t) {
            i = s->n - 1;
            lt = s->keys[i].v;
        } else {
            for (s32 j = 0; j < s->n; j++) {
                if (s->keys[j].t <= t) {
                    lt = t - s->keys[j].t;
                    i = j;
                }
            }
        }
        switch (s->keys[i].type) {
        case 0:
            func_003883F0(s, i, lt);
            break;
        case 1:
            func_003886D0(s, i, lt);
            break;
        case 2:
            func_00388A00(s, i, lt);
            break;
        }
    }
}
