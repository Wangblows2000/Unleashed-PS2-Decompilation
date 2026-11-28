#include "common.h"
struct R { short f0, f2, f4, f6; };
extern "C" R* func_002F6960(void* p, int i);
struct O1103F0 { char pad[0x73C]; int a; int b; int pad2; int n; };
extern "C" char* func_001103F0(O1103F0* o, short k1, int k2, int k3) {
    if (o->n == 0) return 0;
    for (int i = 0; i < o->n; i++) {
        if (k1 == func_002F6960(&o->a - 0, i)->f2)
            if (k2 == func_002F6960(&o->a - 0, i)->f4)
                if (k3 == func_002F6960(&o->a - 0, i)->f6)
                    return (char*)func_002F6960(&o->a - 0, i) + 8;
    }
    return 0;
}
