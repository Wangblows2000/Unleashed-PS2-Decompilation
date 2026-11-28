#include "common.h"
struct En { void* p; int a; char pad[0x18]; };
struct S { char pad[0x30]; En e[16]; };
extern "C" int func_002F9C60(S* s, int n, int ref) {
    En* e = s->e;
    int best = 0x8001;
    int bi = -1;
    for (int i = 0; i < 16; i++, e++) {
        if (i == n) continue;
        if (e->p) {
            int d = e->a - ref;
            int m;
            if (d & 0x8000) m = 0x10000 - (d & 0xFFFF); else m = d & 0xFFFF;
            if (m < best) { best = m; bi = i; }
        }
    }
    return s->e[bi].a;
}
