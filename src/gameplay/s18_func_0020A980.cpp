#include "common.h"
extern "C" f32 D_0087305C;
extern "C" f32 D_008701CC;
extern "C" char* func_00164070();
extern "C" void func_0020AB70(void*);
extern "C" s32 func_00167510(s32, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" f32 func_00164080(void*);
extern "C" f32 func_00184230(void*);
extern "C" void func_0018A620(void*);
extern "C" void func_0020A980(void* a) {
    char* s = func_00164070();
    func_0020AB70(a);
    s32 id; f32 r;
    f32 f;
    if (func_00167510(*(s32*)(s + 0x114), &id, &r, 0x31)) {
        f = r * func_00167660(id);
    } else {
        f = D_0087305C;
    }
    if (func_00164080(a) > f) {
        if (func_00184230(s) < D_008701CC) func_0018A620(s);
    }
}
