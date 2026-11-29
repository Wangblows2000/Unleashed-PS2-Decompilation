#include "common.h"
struct F { f32 v; f32 w; };
struct S { s32 x; F f; };
extern "C" void func_0011AAD0(void* p, F f);
extern "C" void func_001F42E0(void* p, S* s) { func_0011AAD0(p, s->f); }
