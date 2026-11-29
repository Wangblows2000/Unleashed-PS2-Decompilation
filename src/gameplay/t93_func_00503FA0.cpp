#include "common.h"
struct V2 { f32 x, y; };
static inline f32 ax(f32 v, const f32& d, const f32& m) {
    if (v <= d) return 0.0f;
    if (v >= m) return 1.0f;
    return (v - d) / (m - d);
}
static inline void sax(f32& o, f32 v, const f32& d, const f32& m) {
    if (v < 0.0f) o = -ax(-v, d, m);
    else o = ax(v, d, m);
}
extern "C" V2 func_00503FA0(void* self, const f32& x, const f32& y, const f32& d, const f32& m) {
    V2 r;
    sax(r.x, x, d, m);
    sax(r.y, y, d, m);
    return r;
}
