#include "common.h"
struct E { char pad[0x10]; s64 b; s64 a; };
extern "C" void func_00538270(char* p, s32 i, s64 a, s64 b) { E* e = (E*)(p + (i << 4)); e->a = a; e->b = b; }
