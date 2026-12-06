/* ASM FALLBACK (partial): C except an inline asm lq/sq matrix-row copy */
#include "common.h"
struct V4 { f32 x, y, z, w; };
struct M4 { V4 r0, r1, r2, t; } __attribute__((aligned(16)));
extern "C" M4* D_00873C90;
extern "C" void Matrix4_Multiply(M4* out, M4* a, void* b);
extern "C" void func_00536A60(void* d, M4* m);
extern "C" void func_0051E4E0(void* a, void* d) {
    M4 o;
    M4 m;
    M4* g = D_00873C90;
    M4* p = &m;
    asm volatile {
        lq t0, 0x0(g)
        lq t1, 0x10(g)
        lq t2, 0x20(g)
        sq zero, 0x30(p)
        sq t0, 0x0(p)
        sq t1, 0x10(p)
        sq t2, 0x20(p)
    }
    Matrix4_Multiply(&o, p, a);
    g = D_00873C90;
    o.t.x = g->t.x;
    o.t.y = g->t.y;
    o.t.z = g->t.z;
    o.t.w = g->t.w;
    func_00536A60(d, &o);
}
