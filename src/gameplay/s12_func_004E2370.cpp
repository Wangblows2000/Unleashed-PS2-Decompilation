#include "common.h"
extern "C" f32 func_00473400();
struct S12E { char pad[0x370]; int f370; char* f374; };
extern "C" f32 func_004E2370(S12E* s) {
    if (s->f370) {
        if (s->f374) return *(f32*)(s->f374 + 0x110);
        return 0.0f;
    }
    return func_00473400();
}
