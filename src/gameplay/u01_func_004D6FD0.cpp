#include "common.h"
struct S{char pad[0x4C]; u8 b;};
extern "C" void func_004D6FD0(S* p) { if (p->b) return; }
