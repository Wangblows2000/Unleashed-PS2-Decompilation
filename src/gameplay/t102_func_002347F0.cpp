#include "common.h"
// Samples a path at fixed steps to find the point nearest to out->v10 (TENTATIVE roles).
extern "C" void func_001F94C0(void* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct T102S { char pad[0x120]; void* path; char pad2[0x134 - 0x124]; int fixed; char pad3[0x1C0 - 0x138]; f32 a; f32 b; };
struct T102R { char pad[0x10]; C_0084A2C0 v; f32 dist; f32 pos; };
extern "C" f32 func_00238390(void* p);
extern "C" void func_00238560(void* p, f32 t, C_0084A2C0* out);
extern "C" f32 func_001F9500(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_000DB420(void* d, const C_0084A2C0* s);
extern "C" f32 func_00516E00(f32 v);
extern "C" void func_002347F0(T102S* self, T102R* out) {
    f32 total = self->a * self->b;
    f32 step = 0.5f / total;
    f32 t;
    f32 bestT = 0.0f;
    C_0084A2C0 p;
    C_0084A2C0 best;
    f32 bestD = 100000000;
    f32 len = self->fixed ? 1.0f : func_00238390(self->path);
    f32 end = len + 0.5f * step;
    for (t = 0.0f; t <= end; t += step) {
        if (t > len) t = len;
        func_00238560(self->path, t, &p);
        f32 d = func_001F9500(&p, &out->v);
        if (d < bestD) {
            bestD = d;
            func_000DB420(&best, &p);
            bestT = t;
        }
    }
    out->pos = bestT * total;
    out->dist = func_00516E00(bestD);
    func_000DB420(&out->v, &best);
}
