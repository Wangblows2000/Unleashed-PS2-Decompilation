#include "common.h"
extern int D_00871F5C;
struct S { char pad[0x910]; int base; char pad2[0x930 - 0x914]; int tab[1]; };
extern "C" int func_003E43A0(S* s, int i) {
    int k = i + s->base;
    if (k < 0) return D_00871F5C;
    int v = s->tab[k];
    if (v < 0) v = D_00871F5C;
    return v;
}
