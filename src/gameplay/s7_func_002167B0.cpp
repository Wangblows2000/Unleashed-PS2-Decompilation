#include "common.h"
extern f32 D_008709A8;
extern "C" void func_002167F0(void*, f32);
extern "C" void func_002167B0(char* p) { *(f32*)(p + 0x84) = 60.0f; if (0.0f < D_008709A8) *(f32*)(p + 0x84) = 60.0f / D_008709A8; func_002167F0(p, 0.0f); }
