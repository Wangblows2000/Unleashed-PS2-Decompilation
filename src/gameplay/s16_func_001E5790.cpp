#include "common.h"
struct T { f32 a; f32 t; };
struct S { char pad[0x10BC]; int n; T e[5]; };
extern "C" void func_001E5790(S* s, f32 dt) {
    for (int i = 0; i < 5; i++) {
        if (i < s->n) {
            s->e[i].t = s->e[i].t - dt;
            if (s->e[i].t <= 0.0f) {
                for (int j = i; j < 4; j++) {
                    s->e[j].a = s->e[j + 1].a;
                    s->e[j].t = s->e[j + 1].t;
                }
                *(int*)&s->e[4].a = 0;
                *(int*)&s->e[4].t = 0;
                s->n--;
                i--;
            }
        }
    }
}
