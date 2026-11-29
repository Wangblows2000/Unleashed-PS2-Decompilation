#include "common.h"
struct E44 {
    f32 lo[3];
    f32 hi[3];
    f32 pr[3];
    u8 pad[0x44 - 0x24];
};
struct S {
    u8 pad0[0xAD0];
    E44 e[4];
    u8 padBE0[0xD60 - 0xBE0];
    f32 fD60;
    u8 padD64[0x1044 - 0xD64];
    s32 f1044;
    u8 pad1048[0x1190 - 0x1048];
    u8 m1190[0x11F0 - 0x1190];
    s32 f11F0;
};
extern void* D_008730C4;
extern "C" s32 func_002511C0(void* p);
extern "C" f32 func_00984AF0(S* s);
extern "C" s32 func_00680488(void);
extern "C" s32 func_00984B00(S* s, void* p, f32 k);
extern "C" void func_009959E0(S* s);
extern "C" void func_00987DA0(S* s, s32 n, s32 m);
extern "C" s32 func_00995800(S* s) {
    s32 tab[4] = {0, 2, 6, 3};
    u32 i;
    s32 found = -1;
    if (D_008730C4 == 0) return 0;
    if (func_002511C0(D_008730C4) == 0) return 0;
    f32 f = func_00984AF0(s);
    for (i = 0; i < 4; i++) {
        s32 k = tab[i];
        s32 in = 0;
        f32 lo = s->e[k].lo[s->f11F0];
        f32 hi = s->e[k].hi[s->f11F0];
        if (f >= lo && f <= hi) in = 1;
        if (in) {
            u32 p = s->e[k].pr[s->f11F0];
            s32 b = p < (u32)(func_00680488() % 100);
            if (!b) {
                found = k;
                break;
            }
        }
    }
    if (found > -1) {
        if (found == 3) {
            if (func_00984B00(s, s->m1190, 120.0f) == 0) return 1;
            s->fD60 = 40.0f;
            func_009959E0(s);
        }
        s->f1044 = 0;
        func_00987DA0(s, found, 2);
        return 1;
    }
    return 0;
}
