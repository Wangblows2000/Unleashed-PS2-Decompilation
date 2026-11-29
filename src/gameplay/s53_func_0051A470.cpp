#include "common.h"
extern "C" f32 func_00516E20(f32);
extern "C" void func_0051A470(char* v, int i) {
    char* p = v + (i << 4);
    char* q = p + 4;
    char* r = p + 8;
    f32 s = func_00516E20(*(f32*)q * *(f32*)q + *(f32*)p * *(f32*)p + *(f32*)r * *(f32*)r);
    *(f32*)p = *(f32*)p * s;
    *(f32*)q = *(f32*)q * s;
    *(f32*)r = *(f32*)r * s;
}
