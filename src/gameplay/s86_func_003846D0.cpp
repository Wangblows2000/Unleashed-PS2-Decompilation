#include "common.h"
struct A { char p[0x5C]; f32 f5c; f32 f60; };
extern "C" void* func_00164070();
extern "C" int func_002F9560();
extern "C" int func_00380120(void*);
extern "C" void func_0037E400(void*, const char*);
extern "C" f32* func_00164090(A*);
extern f32 D_0087006C;
extern char D_007EDAB0[], D_007EDAB8[];
extern "C" void func_003846D0(A* a) {
    void* o = func_00164070();
    if (func_002F9560() == 0) {
        if (func_00380120(o)) {
            func_0037E400(o, D_007EDAB0);
        } else {
            a->f5c = a->f5c + D_0087006C * *func_00164090(a);
            if (a->f60 < a->f5c) func_0037E400(o, D_007EDAB8);
        }
    }
}
