#include "common.h"
struct Clip { s32 pad; f32 start; f32 end; };
struct Anim { Clip* clip; s32 pad4; u32 flags; f32 t; };
extern "C" void func_003D8760(Anim* a);
extern "C" void func_003D8820(Anim* a, f32 t);
extern "C" void func_003D8670(Anim* a, f32 dt) {
    if (a->clip == 0) return;
    if (!(a->flags & 1)) return;
    f32 start = a->clip->start;
    f32 end = a->clip->end;
    if (a->flags & 4) {
        f32 t = a->t - dt;
        a->t = t;
        if (t < start) {
            if (a->flags & 2) a->t = end - (start - t);
            else { a->t = start; func_003D8760(a); }
        }
    } else {
        f32 t = a->t + dt;
        a->t = t;
        if (t >= end) {
            if (a->flags & 2) a->t = start + (t - end);
            else { a->t = end; func_003D8760(a); }
        }
    }
    func_003D8820(a, a->t);
}
