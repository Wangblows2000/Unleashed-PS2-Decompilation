#include "common.h"
struct V2 { f32 x, y; };
extern "C" f32 sqrtf(f32);
extern "C" void func_0028C280(V2*, int, V2*);
extern "C" V2 func_00280E70(char* h) {
        V2 q; V2 r; V2 o;
    q.x = 0.0f; q.y = 0.0f;
    r.y = 0.0f; r.x = 1.0f;
    func_0028C280(&q, *(int*)(h + 0xC), &q);
    func_0028C280(&r, *(int*)(h + 0xC), &r);
    f32 dx = r.x - q.x;
    f32 dy = r.y - q.y;
    o.x = sqrtf(dx * dx + dy * dy);
    r.x = 0.0f; q.x = 0.0f;
    r.y = 1.0f; q.y = 0.0f;
    func_0028C280(&q, *(int*)(h + 0xC), &q);
    func_0028C280(&r, *(int*)(h + 0xC), &r);
    f32 ex = r.x - q.x;
    f32 ey = r.y - q.y;
    o.y = sqrtf(ex * ex + ey * ey);
    return o;
}
