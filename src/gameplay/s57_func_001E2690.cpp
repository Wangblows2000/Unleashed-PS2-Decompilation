#include "common.h"
extern "C" int D_008731D0; extern "C" int D_008731D4; extern "C" int D_008731CC;
extern "C" int D_008731C8; extern "C" int D_008731C4; extern "C" int D_008731E0;
extern "C" int D_008731DC; extern "C" int D_008731D8;
extern "C" int func_00188F90(int);
extern "C" int func_002A6550(int, int);
extern "C" void func_001E2690(int* s, int a) {
    int v = func_00188F90(a);
    if (func_002A6550(v, D_008731D0)) *s = D_008731E0;
    else if (func_002A6550(v, D_008731D4)) *s = D_008731E0;
    else if (func_002A6550(v, D_008731CC)) *s = D_008731DC;
    else if (func_002A6550(v, D_008731C8)) *s = D_008731DC;
    else if (func_002A6550(v, D_008731C4)) *s = D_008731D8;
    else *s = D_008731D8;
}
