#include "common.h"
struct O { char pad[0x11AC]; int a; int b; };
extern "C" void func_0098AF20(O* p);
extern "C" void func_0098AF10(O* p) { p->a = 0; p->b = 0; func_0098AF20(p); }
