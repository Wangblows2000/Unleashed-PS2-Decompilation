#include "common.h"
struct E { int w[33]; };
extern E D_0089C190[8];
extern "C" void func_0051F3F0(int i, int v) {
    if (i < 8) D_0089C190[i].w[0] = v;
}
