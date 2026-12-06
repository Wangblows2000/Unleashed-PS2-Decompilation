// near miss: 4/26, frame slots and return copy go through temp, not a0
#include "common.h"
struct V3 { f32 x, y, z; };
union U { f32 f; u32 i; };
struct V4 { V3 a; U w; };
inline V4 mk(V3 p, U q) { V4 r; r.a = p; r.w = q; return r; }
extern "C" V4 func_001CF860(const V3* v, U w) {
    return mk(*v, w);
}
