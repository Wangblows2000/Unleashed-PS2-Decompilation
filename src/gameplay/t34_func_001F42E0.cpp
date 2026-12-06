#include "common.h"
struct F { f32 v; f32 w; };
struct S { s32 x; F f; };
extern "C" void sq_pushobject(void* p, F f);
extern "C" void func_001F42E0(void* p, S* s) { sq_pushobject(p, s->f); }
