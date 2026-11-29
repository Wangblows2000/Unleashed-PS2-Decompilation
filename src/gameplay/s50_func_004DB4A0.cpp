#include "common.h"
class UnkVirt_004DB4A0 { public: virtual void v0(); virtual s32* v1(); };
extern "C" s32 func_00681890(s32 a, s32 b);
extern "C" s32 D_007A6000[];
extern "C" s32 D_00805530[];
static inline int eq(s32 a, s32 b) { return a == b; }
extern "C" u8* func_004DB4A0(UnkVirt_004DB4A0** pp) {
    bool ok = false;
    if (pp) {
        UnkVirt_004DB4A0* o = *pp;
        s32* q;
        if (o) q = o->v1(); else q = D_007A6000;
        if (eq(func_00681890(*q, D_00805530[0]), 0)) ok = true;
    }
    if (ok) return (u8*)*pp + 4;
    return 0;
}
