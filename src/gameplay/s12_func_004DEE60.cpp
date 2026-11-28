#include "common.h"
extern "C" int func_00681890(void* a, void* b);
struct E12 { char* name; int v; };
extern E12 D_00811DA0[];
extern "C" int func_004DEE60(void* s) {
    E12* e = D_00811DA0;
    while (*e->name) {
        if (!func_00681890(e->name, s)) return e->v;
        e++;
    }
    return -1;
}
