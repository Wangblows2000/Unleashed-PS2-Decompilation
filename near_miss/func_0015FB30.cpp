// near miss: 3/26, one V stack copy and int-typed w copy still optimised away
#include "common.h"
struct V_0015FB30 { f32 x, y, z; };
union W_0015FB30 { f32 f; s32 i; };
struct R_0015FB30 {
    V_0015FB30 v;
    W_0015FB30 w;
    R_0015FB30(V_0015FB30 a, W_0015FB30 b) : v(a), w(b) {}
};
extern "C" R_0015FB30 func_0015FB30(const V_0015FB30& p, s32 bits) {
    W_0015FB30 x;
    x.i = bits;
    W_0015FB30 t;
    t.f = x.f;
    V_0015FB30 a;
    a = p;
    return R_0015FB30(a, t);
}
