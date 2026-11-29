#include "common.h"
struct H { short h0; short h2; int w4; char pad[0xA]; short h12; };
struct B { int f0; int f4; int f8; H* fc; };
struct O { char pad[0x38]; int f38; };
extern int D_00873E48;
extern "C" int func_00528400(O*, int, int);
extern "C" int func_00528530(O* o, int a, B* b) {
    int n = 0x10;
    if (D_00873E48 == 1) {
        n = 0x40;
        n += 0x20;
    } else {
        n += 4;
    }
    int s0 = (int)b + ((n + 0x3F) & -0x40);
    int r = func_00528400(o, a, s0);
    switch (r) {
    case 0:
        b->f0 = 0;
        return 1;
    case -2:
        return 0;
    }
    b->f4 = a;
    H* h = (H*)((char*)b + 0x10);
    b->f8 = o->f38;
    b->fc = h;
    if (D_00873E48 == 1) {
        h->h2 = 0x5000;
        h->h0 = 0;
        h->w4 = s0 + 0x20;
        h->h12 = 0x6000;
    } else {
        *(int*)h = s0;
    }
    b->f0 = 1;
    return r;
}
