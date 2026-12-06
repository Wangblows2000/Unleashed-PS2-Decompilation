#include "common.h"
struct Q { f32 a, b, c, d; Q(f32 x, f32 y, f32 z, f32 w) : a(x), b(y), c(z), d(w) {} };
struct H { char pad[4]; s16 n; };
struct O { char pad[0x20]; void* p; void* q; };
extern "C" void* D_00872F58;
extern "C" f32 D_00870654;
extern "C" H* func_00552A30(void* g, s32 a, s32 b);
extern "C" void* hkpCapsuleShape_Construct(H* h, Q* a, Q* b, f32 f);
extern "C" void func_0034FE10(O* o) {
    H* h = func_00552A30(D_00872F58, 0x40, 0x26);
    h->n = 0x40;
    if (h) {
        Q b(0, 5.0f, 0, 0);
        Q a(0, 0, 0, 0);
        h = (H*)hkpCapsuleShape_Construct(h, &a, &b, D_00870654);
    }
    o->p = h;
    h = func_00552A30(D_00872F58, 0x40, 0x26);
    h->n = 0x40;
    if (h) {
        Q b(0, 5.0f, 0, 0);
        Q a(0, 0, 0, 0);
        h = (H*)hkpCapsuleShape_Construct(h, &a, &b, 1.0f);
    }
    o->q = h;
}
