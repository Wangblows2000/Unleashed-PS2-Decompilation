#include "common.h"
extern "C" {
extern int D_007C8030[];
extern int D_007C8034[];
extern int D_007C8038[];
extern int D_007C803C[];
extern int D_007C8040[];
extern int D_007C8044[];
extern int D_007C8048[];
struct S { char pad[0x2774]; unsigned m; };
int func_0024A760(S* s, int i) {
    switch (s->m) {
    case 4: return D_007C8030[i * 7];
    case 3: return D_007C8044[i * 7];
    case 2: return D_007C8034[i * 7];
    case 5: return D_007C8048[i * 7];
    case 7: return D_007C8040[i * 7];
    case 8: return D_007C803C[i * 7];
    case 9:
    default: return D_007C8038[i * 7];
    }
}
}
