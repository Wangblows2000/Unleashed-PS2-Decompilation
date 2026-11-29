#include "common.h"
struct P { char pad[0xC]; f32 a, b, c, d; };
extern "C" void func_002F6A00(P* p) {
    int ok = 1;
    if (p->a < 0.0f || 0.999f <= p->a) ok = 0;
    if (p->b <= 0.001f || 1.0f < p->b) ok = 0;
    if ((f32)10000 < p->c) ok = 0;
    if ((f32)10000 < p->d) ok = 0;
    if (!ok) {
        p->a = 0.0f; p->b = 1.0f; p->c = 50.0f; p->d = 200.0f;
    }
}
