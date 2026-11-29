#include "common.h"
struct O { char pad[0x11AC]; int a; int b; };
extern "C" void func_0098AAD0(O* p);
extern "C" void func_0098AAC0(O* p) { p->a = 0; p->b = 0; func_0098AAD0(p); }
