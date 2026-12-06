#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct Mtx { f32 m[16]; };
struct V3 { f32 x, y, z; };
struct S {
    char pad0[0x130];
    V3 v130;
    char pad13C[0x140 - 0x13C];
    char v140[0x10];
    V3 v150;
    char pad15C[0x160 - 0x15C];
    V3 v160;
    char pad16C[0x170 - 0x16C];
    f32 f170;
    f32 f174;
    s32 n178;
};
extern "C" Mtx func_001F8A30(void* p);
extern "C" CVector func_002BEEC0(S* s, const Mtx& m, s32 n);
extern "C" CVector func_000DB420(V3* v, const CVector& b);
extern "C" V3* func_002BF170(S* s, s32 n, f32 dt) {
    s->v150.y += dt;
    if (n != 0) {
        s->n178 += n;
        func_000DB420(&s->v160, func_002BEEC0(s, func_001F8A30(s->v140), s->n178));
    }
    f32 lim = 0.39999998f + s->f174;
    if (s->v150.y < lim) {
        s->v150.y = lim;
    } else {
        lim = -1.1999999f + s->f170;
        if (s->v150.y > lim) s->v150.y = lim;
    }
    s->v150.x = s->v130.x + 0.39999998f * s->v160.x;
    s->v150.z = s->v130.z + 0.39999998f * s->v160.z;
    return &s->v150;
}
