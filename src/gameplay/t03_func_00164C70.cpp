#include "common.h"
struct RC { s64 n; };
struct SC { RC* pi; SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->n++; } };
struct SP { void* px; SC pn; };
class O_00164C70 {
public:
    f32 f0; f32 f4; s32 f8; s32 fC; SP a; SP b;
    O_00164C70(SP x, SP y, f32 f);
};
O_00164C70::O_00164C70(SP x, SP y, f32 f) : f0(1.0f), f4(f), f8(0), fC(2), a(x), b(y) {}
