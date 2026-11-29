#include "common.h"
extern "C" int D_008731BC;
extern "C" int func_002A66B0(int);
extern "C" int func_002A6730(int, int);
extern "C" int func_0044A820(char* self, int a) {
    int r = 0;
    if (func_002A66B0(D_008731BC)) {
        int st = *(int*)(self + 0x1A0);
        if (st == 0) r = 1;
        else if (st == 1) { if (func_002A6730(4, a)) r = 1; }
        else if (st == 2) { r = 0; }
        else if (st == 3) { if (func_002A6730(5, a)) r = 1; }
        else r = 1;
    }
    return r;
}
