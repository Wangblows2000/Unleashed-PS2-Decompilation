#include "common.h"
struct Unk61D0 { char pad[0x70]; f32 f70; u8 b74; };
struct Unk164 { char pad[0x114]; void* p114; };
extern "C" Unk164* func_00164070(void*);
extern "C" s32 func_001E06C0(void*, void*);
extern "C" f32 func_001E5860(void*);
extern "C" f32 func_0017F480(void*);
extern "C" s32 func_00167510(void*, void*, void*, s32);
extern "C" f32 func_00167660(void*);
extern "C" void func_0016E2C0(void*, s32);
extern "C" s32 func_0016E260(void*);
extern f32 D_00872EC4;
extern "C" void func_001B61D0(Unk61D0* a) {
    Unk164* s0 = func_00164070(a);
    if (func_001E06C0(s0, a) && 0.0f == func_001E5860(s0)) {
        if (a->b74 == 0) {
            a->f70 = a->f70 + func_0017F480(s0);
            void* q; f32 w;
            f32 t;
            if (func_00167510(s0->p114, &q, &w, 0x67)) t = w * func_00167660(q);
            else t = D_00872EC4;
            if (a->f70 > t) {
                a->b74 = 1;
                func_0016E2C0(s0, 0xB0);
            }
        } else if (func_0016E260(s0)) {
            a->b74 = 0;
            func_0016E2C0(s0, 1);
            a->f70 = 0;
        }
    } else {
        if (a->b74) {
            a->b74 = 0;
            func_0016E2C0(s0, 1);
        }
        a->f70 = 0;
    }
}
