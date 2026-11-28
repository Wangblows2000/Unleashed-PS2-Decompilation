#include "common.h"
struct En { void* p; int a; f32 f; int w; char pad[0x10]; };
struct S { char pad[0x10]; int cnt; f32 sum; int mn; char pad2[0x14]; En e[16]; };
extern "C" void func_002F9BF0(S* s) {
    En* e = s->e;
    s->sum = 0;
    s->mn = 100;
    s->cnt = 0;
    for (int i = 0; i < 16; i++, e++) {
        if (e->p) {
            s->cnt++;
            s->sum += e->f;
            if (e->w < s->mn) s->mn = e->w;
        }
    }
}
