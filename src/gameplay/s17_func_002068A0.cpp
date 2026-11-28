#include "common.h"
struct O { char pad[0x114]; int f; };
extern f32 D_00873048;
extern "C" O* func_00164070();
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 func_00164080(void*);
extern "C" void func_0018A620(O*);
extern "C" void func_002068A0(void* a) {
    O* o = func_00164070();
    int k;
    f32 v;
    f32 t;
    if (func_00167510(o->f, &k, &v, 0x31)) t = v * func_00167660(k);
    else t = D_00873048;
    if (func_00164080(a) > t) func_0018A620(o);
}
