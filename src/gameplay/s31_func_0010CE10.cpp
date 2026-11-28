#include "common.h"
struct Flags { unsigned char f0 : 1; unsigned char f1 : 1; unsigned char f2 : 1; unsigned char f3 : 1; unsigned char f4 : 1; unsigned char f5 : 1; };
extern "C" Flags D_007A9300[];
extern "C" int func_0010CE10(int idx, unsigned int which) {
    int r = 1;
    switch (which) {
    case 0: r = D_007A9300[idx].f0; break;
    case 1: r = D_007A9300[idx].f1; break;
    case 2: r = D_007A9300[idx].f2; break;
    case 3: r = D_007A9300[idx].f3; break;
    case 4: r = D_007A9300[idx].f4; break;
    case 5: r = D_007A9300[idx].f5; break;
    }
    return r;
}
