#include "common.h"
extern "C" f32 D_00873068;
extern "C" char* func_00164070();
extern "C" s32 func_00167510(s32, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" f32 func_00164080(void*);
extern "C" void func_0018A620(void*);
extern "C" void func_0020B5A0(void* a) {
    char* s = func_00164070();
    s32 id; f32 r;
    f32 f;
    if (func_00167510(*(s32*)(s + 0x114), &id, &r, 0x31)) {
        f = r * func_00167660(id);
    } else {
        f = D_00873068;
    }
    if (func_00164080(a) > f) func_0018A620(s);
}
