#include "common.h"
struct G { char pad[0x9B4]; int m; int p; f32 t; };
extern "C" G* D_008732D0;
extern "C" u32 func_002F9570() {
    u8 r = 1;
    G* g = D_008732D0;
    if (g->m != 1) {
        if (g->t <= 0.0f) r = 0;
    }
    return r;
}
