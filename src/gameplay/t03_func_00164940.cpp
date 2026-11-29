#include "common.h"
struct RC { s64 n; };
struct SC { RC* pi; SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->n++; } };
struct SP { void* px; SC pn; };
class O_00164940 {
public:
    f32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; SP a;
    O_00164940(SP x, s32 c);
};
O_00164940::O_00164940(SP x, s32 c) : f0(1.0f), f4(0), f8(0), fC(c), f10(0), f14(0), a(x) {}
