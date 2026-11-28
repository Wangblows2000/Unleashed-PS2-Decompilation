#include "common.h"
extern "C" f32 D_00873064;
extern "C" char* func_00164070();
extern "C" void func_0020ABF0(void*);
extern "C" s32 func_00167510(s32, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" void func_0018FDB0(void*, f32);
extern "C" void func_0020B480(char* a) {
    char* s = func_00164070();
    func_0020ABF0(a);
    if (*(u8*)(a + 0x75) == 0) {
        s32 id; f32 r;
        f32 f;
        if (func_00167510(*(s32*)(s + 0x114), &id, &r, 0x70)) {
            f = r * func_00167660(id);
        } else {
            f = D_00873064;
        }
        func_0018FDB0(s, f);
    }
}
