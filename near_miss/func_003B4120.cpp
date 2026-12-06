// near miss: 19/28, three float stores to 0xC0C..0xC14 in wrong order
#include "common.h"
extern "C" s32 D_0087F7B0[];
extern "C" s32 D_0087F7C4[];
struct V39CED0 { f32 x, y, z; };
extern "C" V39CED0 func_0039CED0(void* self, s32 idx);
extern "C" f32 func_0039CFA0(void* self, s32 idx);
struct Obj3B4120 {
    char pad[0xC08];
    f32 f;
    V39CED0 v;
};
static inline void SetV(V39CED0* d, const V39CED0& v) {
    f32 a = v.x;
    f32 b = v.y;
    f32 c = v.z;
    d->z = c;
    d->x = a;
    d->y = b;
}
extern "C" void func_003B4120(Obj3B4120* s) {
    s32 idx = D_0087F7B0[0];
    if (D_0087F7C4[0] == 0) {
        SetV(&s->v, func_0039CED0(s, idx));
        s->f = s->v.x;
    } else {
        s->f = func_0039CFA0(s, idx);
    }
}
