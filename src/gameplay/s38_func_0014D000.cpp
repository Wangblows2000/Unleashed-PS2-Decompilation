#include "common.h"
struct P38 { u32 flags; P38* p4; char pad[0x10]; int n18; };
extern "C" void func_001576B0(void* a, void* b);
extern "C" int func_001572A0(void* a, void* b, int c, int d, int e);
extern "C" int func_0014D000(void* a0, int op, P38* o, void* a3, int t0) {
    int k;
    switch (op) {
    case 0x2B: k = 0; break;
    case 0x2D: k = 1; break;
    case 0x2F: k = 3; break;
    case 0x2A: k = 2; break;
    case 0x25: k = 5; break;
    default: k = 0; break;
    }
    if (o->flags & 0x02000000) {
        if (o->p4->n18) {
            func_001576B0(a0, o);
            func_001576B0(a0, a3);
            return func_001572A0(a0, o->p4, k, 2, t0);
        }
    }
    return 0;
}
