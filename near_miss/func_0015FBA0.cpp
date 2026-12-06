// near miss: 3/26, one V3 stack copy missing; frame 0x20 vs 0x30
#include "common.h"
union U { f32 f; s32 i; };
struct V3 { f32 x, y, z; };
struct V4 { f32 x, y, z; s32 w; V4(V3 v, s32 ww) : x(v.x), y(v.y), z(v.z), w(ww) {} };
inline V4 mk(V3 v, f32 w) { return V4(v, *(s32*)&w); }
extern "C" V4 func_0015FBA0(const V3* a, U w) { return mk(*a, w.f); }
