#include "common.h"
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" f32 D_00872F28;
struct E001E5660 { f32 a; f32 b; };
struct S001E5660 {
    char pad0[0x114];
    void* m114;
    char pad118[0xDFC - 0x118];
    f32 mDFC;
    char padE00[0xE08 - 0xE00];
    u32 mE08;
    char padE0C[0x10BC - 0xE0C];
    s32 count;
    E001E5660 q[5];
};
extern "C" void func_001E5660(S001E5660* p) {
    if (p->count > 0) {
        s32 id;
        f32 scale;
        f32 add = p->q[0].a;
        f32 m;
        if (func_00167510(p->m114, &id, &scale, 0x134)) {
            m = scale * func_00167660(id);
        } else {
            m = D_00872F28;
        }
        f32 lim = (f32)p->mE08 * m;
        f32 v = p->mDFC + add;
        lim = (lim < v) ? lim : v;
        f32 r = 0.0f;
        p->mDFC = (r > lim) ? r : lim;
        p->count--;
        for (s32 i = 0; i < 4; i++) {
            p->q[i] = p->q[i + 1];
        }
        p->q[4].a = 0.0f;
        p->q[4].b = 0.0f;
    }
}
