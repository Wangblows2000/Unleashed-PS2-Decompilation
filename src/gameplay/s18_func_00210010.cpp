#include "common.h"
extern "C" f32 D_00870078;
struct O { char p0[0xD0]; char* arr; s32 n; };
extern "C" f32 func_0020FDF0(void*, void*, void*);
extern "C" s32 func_00210010(O* o, void* a) {
    s32 best = -1;
    f32 m = D_00870078;
    for (s32 i = 0; i < o->n; i++) {
        f32 f = func_0020FDF0(o, a, o->arr + i * 0x30);
        if (f < m) { m = f; best = i; }
    }
    return best;
}
