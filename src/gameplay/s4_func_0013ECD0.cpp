#include "common.h"
struct A { u32 t; int v; };
extern "C" int func_0013ECD0(A* a) {
    switch (a->t) {
    case 0x01000001: return 0;
    case 0x05000002: return a->v;
    }
    return 0;
}
