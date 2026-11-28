#include "common.h"
struct G { char pad[0x164]; int n; };
extern "C" G* D_00872F48;
extern "C" void func_001DB390(void* self, int d) {
    G* g = D_00872F48;
    g->n += d;
    int* p = &g->n;
    if (*p > 99) *p = 99;
    if (*p < 1) *p = 1;
}
