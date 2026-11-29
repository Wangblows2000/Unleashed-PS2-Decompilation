#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct G { char pad0[0xF0]; f32 px, py, pz, pw; f32 q[4]; char pad1[0x50]; f32 f; };
extern G* D_00872F48;
extern "C" void func_001F9760(C_0084A2C0* o, void* a);
extern "C" int func_003D5800(void* a, void* b, f32 c, void* d, f32 e);
extern "C" int func_001F81F0(void* a, f32 r) {
    G* g = D_00872F48;
    f32 f = g->f;
    f32* p = &g->px;
    f32* q = g->q;
    C_0084A2C0 v;
    func_001F9760(&v, a);
    f32 t = 10.0f + r;
    f32 dx = v.x - p[0];
    if (dx > t || dx < -t) return 0;
    f32 dz = v.z - p[2];
    if (dz > t || dz < -t) return 0;
    return func_003D5800(q, p, f, a, r);
}
