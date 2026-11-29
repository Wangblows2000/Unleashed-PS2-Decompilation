#include "common.h"
extern "C" int func_00182E50(void* a);
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" f32 func_00167660(int a);
extern "C" f32 D_00872F28;
extern "C" f32 func_001DFCC0(char* self) {
    if (func_00182E50(self)) {
        int h1; f32 g1; f32 k1;
        if (func_00167510(*(int*)(self + 0x114), &h1, &g1, 0xC1)) k1 = g1 * func_00167660(h1);
        else k1 = D_00872F28;
        int h2; f32 g2; f32 k2;
        if (func_00167510(*(int*)(self + 0x114), &h2, &g2, 0xB4)) k2 = g2 * func_00167660(h2);
        else k2 = D_00872F28;
        return k1 * k2;
    } else {
        int h3; f32 g3; f32 k3;
        if (func_00167510(*(int*)(self + 0x114), &h3, &g3, 0xCA)) k3 = g3 * func_00167660(h3);
        else k3 = D_00872F28;
        int h4; f32 g4; f32 k4;
        if (func_00167510(*(int*)(self + 0x114), &h4, &g4, 0xB4)) k4 = g4 * func_00167660(h4);
        else k4 = D_00872F28;
        return k3 * k4;
    }
}
