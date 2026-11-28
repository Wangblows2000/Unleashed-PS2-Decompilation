#include "common.h"
struct A { char pad[0x114]; int a; char pad2[0x25C]; int b; int c; };
extern "C" void* func_0016C030(void*);
extern "C" int func_0018D3A0(void*);
extern "C" int func_0017AC40(A* a) {
    switch (func_0018D3A0(func_0016C030(a))) {
    case 0: return a->a;
    case 1: return a->b;
    }
    return 0;
}
