// near miss: 3/26, one V3 stack copy and 0x10 frame missing
#include "common.h"
struct V3 { f32 x, y, z; };
union W { u32 i; f32 f; };
struct R { V3 v; u32 w; R(V3 a, u32 b) : v(a), w(b) {} };
extern "C" R func_001CF7F0(const V3* p, u32 bits) { W u; u.i = bits; f32 f = u.f; V3 a = *p; return R(a, *(u32*)&f); }
/* original: *p -> 0x18(sp) -> 0x8(sp) -> result; arg a2 spilled to 0x2C, float copy to 0x28, word copy to 0xC(a0) */
