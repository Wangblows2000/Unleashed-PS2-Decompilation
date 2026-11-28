#include "common.h"
struct A { char pad[0x114]; int a; char pad2[0x25C]; int b; int c; };
extern "C" int func_0017AC10(A* a) {
    switch (a->c) {
    case 0: return a->a;
    case 1: return a->b;
    }
    return 0;
}
