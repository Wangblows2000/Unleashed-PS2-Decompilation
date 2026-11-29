#include "common.h"
extern "C" f32 func_00516E00(f32);
struct P2 { f32 x, y; };
extern "C" void func_00418830(void* self, P2* pts) {
    for (s32 i = 0; i < 15; i++) {
        P2* p = &pts[i];
        f32* nx = &p[1].x;
        f32* ny = &p[1].y;
        f32 dy, dx;
        dx = p[0].x - *nx;
        dy = p[0].y - *ny;
        f32 len = func_00516E00(dx * dx + dy * dy);
        f32 d;
        dx /= len;
        dy /= len;
        if (len > 3.5f) d = len - 3.5f; else d = 0.0f;
        *nx = 0.0f + *nx + dx * d;
        *ny = 0.0f + *ny + dy * d;
    }
}
