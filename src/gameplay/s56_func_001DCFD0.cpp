#include "common.h"
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" f32 func_00167660(int a);
extern "C" f32 D_00872F28;
struct Ent { u8 f; f32 v; };
extern "C" void func_001DCFD0(char* self, Ent* s) {
    if (!s[0].f) {
        int h; f32 g; f32 k;
        if (func_00167510(*(int*)(self + 0x114), &h, &g, 0xD1)) k = g * func_00167660(h);
        else k = D_00872F28;
        s[0].f = 1;
        s[0].v = k;
    }
    if (!s[1].f) {
        int h; f32 g; f32 k;
        if (func_00167510(*(int*)(self + 0x114), &h, &g, 0xD2)) k = g * func_00167660(h);
        else k = D_00872F28;
        s[1].f = 1;
        s[1].v = k;
    }
    if (!s[2].f) {
        int h; f32 g; f32 k;
        if (func_00167510(*(int*)(self + 0x114), &h, &g, 0xD3)) k = g * func_00167660(h);
        else k = D_00872F28;
        s[2].f = 1;
        s[2].v = k;
    }
}
