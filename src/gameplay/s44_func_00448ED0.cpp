#include "common.h"
struct S44G { char pad[0x20]; void* p; };
struct S44H { char pad[4]; u16 h; };
struct S44V { f32 x, y, z; s32 w; };
extern "C" void* D_00872F58;
extern "C" f32 D_008707F4;
extern "C" f32 D_008711E0;
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpBoxShape_Construct(void*, S44V*, f32);
extern "C" void func_00448ED0(S44G* self) {
    void* r = func_00552A30(D_00872F58, 0x30, 0x26);
    ((S44H*)r)->h = 0x30;
    if (r) {
        S44V v;
        v.x = D_008707F4;
        v.y = D_008707F4;
        v.z = D_008707F4;
        v.w = 0;
        r = hkpBoxShape_Construct(r, &v, D_008711E0);
    }
    self->p = r;
}
