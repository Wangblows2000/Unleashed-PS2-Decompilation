#include "common.h"
extern "C" f32 D_00873938;
extern "C" char* func_00164070();
extern "C" void func_0049F9F0(void*);
extern "C" void func_0020A630(void*);
extern "C" s32 func_0016E260(void*);
extern "C" void func_004A0540(void*);
extern "C" s32 func_00167510(void*, void*, void*, int);
extern "C" f32 func_00167660(s32);
extern "C" f32 func_00164080(void*);
extern "C" void func_0018A620(void*);
extern "C" void func_004CB480(void* self) {
    char* h = func_00164070();
    if (*(u8*)(h + 0x1418)) func_0049F9F0(h);
    if (*(u8*)(h + 0x12C1) == 0) {
        func_0020A630(self);
    } else {
        if (func_0016E260(h)) func_004A0540(h);
        s32 a;
        f32 b;
        f32 t;
        if (func_00167510(*(void**)(h + 0x14D8), &a, &b, 0x15A)) {
            t = b * func_00167660(a);
        } else {
            t = D_00873938;
        }
        if (func_00164080(self) > t) func_0018A620(h);
    }
}
