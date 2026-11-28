#include "common.h"
struct M { f32 a[3]; f32 pad; f32 b[3]; };
extern "C" M* func_0051CD00(int);
extern "C" f32 func_00516E00(f32);
extern int D_00872D78;
extern "C" void func_000FEC80(f32* out) {
    M* m = func_0051CD00(D_00872D78);
    out[0] = func_00516E00(m->a[0] * m->a[0] + m->a[1] * m->a[1] + m->a[2] * m->a[2]);
    out[1] = func_00516E00(m->b[0] * m->b[0] + m->b[1] * m->b[1] + m->b[2] * m->b[2]);
}
