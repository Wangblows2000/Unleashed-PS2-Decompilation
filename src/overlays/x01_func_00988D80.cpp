#include "common.h"
struct O { char pad[0x11AC]; int a; int b; };
extern "C" void func_00988D90(O* p);
extern "C" void func_00988D80(O* p) { p->a = 0; p->b = 0; func_00988D90(p); }
