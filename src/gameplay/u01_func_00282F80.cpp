#include "common.h"
struct R { s32 h; f32 v; } __attribute__((aligned(8)));
extern "C" R func_00280DC0(s32);
extern "C" void func_0028F530(R*, f32*);
struct S { char pad[0x34]; s32 x; };
extern "C" f32 func_00282F80(S* s) { R c = func_00280DC0(s->x); func_0028F530(&c, &c.v); return c.v; }
