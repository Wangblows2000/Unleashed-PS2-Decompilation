#include "common.h"
extern "C" void func_0014A150(void* p, void* b, s32 f);
struct A { char pad[0x80]; char* f80; };
extern "C" void func_00116B70(A* a, s32* b) {
    s32 f = *b;
    if (f & 0x08000000) func_0014A150(a->f80 + 0x18, b, f);
}
