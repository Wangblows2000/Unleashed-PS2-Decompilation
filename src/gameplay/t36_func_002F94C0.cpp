#include "common.h"
struct E2F94C0 { char pad[0x64]; f32 f; char pad2[0x250 - 0x68]; };
struct G2F94C0 { E2F94C0 e[1]; E2F94C0* get(s32 n) { return &e[n]; } };
extern "C" G2F94C0* D_008732D0;
extern "C" f32 func_002F94C0(s32 i) {
    if (i == 0) return D_008732D0->e[0].f;
    i--;
    return D_008732D0->get(i)->f;
}
