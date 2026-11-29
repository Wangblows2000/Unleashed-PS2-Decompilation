#include "common.h"
struct Z {};
extern "C" void func_000F1B10(void* a, void* b, void* c, Z z);
extern "C" void func_000F1AF0(void* a, void* b, void* c) { Z z; func_000F1B10(a, b, c, z); }
