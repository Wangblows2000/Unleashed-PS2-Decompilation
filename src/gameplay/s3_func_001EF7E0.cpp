#include "common.h"
extern "C" f32 D_00872F4C, D_00872F50;
extern "C" void func_001EF7E0(char* s) {
    D_00872F4C = *(f32*)(s + 0xB4);
    f32 v = *(f32*)(s + 0xB8);
    if (v < 3.0f) D_00872F50 = 3.0f;
    else if (v > 40.0f) D_00872F50 = 40.0f;
    else D_00872F50 = v;
}
