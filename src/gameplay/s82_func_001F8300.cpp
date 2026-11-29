#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct G { char pad0[0xF0]; f32 px, py, pz, pw; f32 q[4]; char pad1[0x50]; f32 f; };
extern G* D_00872F48;
extern "C" C_0084A2C0 func_001F9D00(void* a);
extern "C" int func_003D5700(void* a, void* b, f32 c, void* d, void* e);
extern "C" int func_001F8300(f32* a, void* b) {
    G* g = D_00872F48;
    f32 f = g->f;
    f32* p = &g->px;
    f32* q = g->q;
    C_0084A2C0 v = func_001F9D00(b);
    f32 t = 10.0f + a[0];
    f32 dx = v.x - p[0];
    if (dx > t || dx < -t) return 0;
    t = 10.0f + a[2];
    f32 dz = v.z - p[2];
    if (dz > t || dz < -t) return 0;
    return func_003D5700(q, p, f, a, b);
}
