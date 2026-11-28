#include "common.h"
extern "C" f32 D_008711BC;
extern "C" int func_001E4F70(void*);
extern "C" void func_001E4FE0(void*, int, int, f32);
extern "C" void func_001E4FC0(void*, int);
extern "C" void func_001E4EA0(void* s, int x) {
    if (func_001E4F70(s)) {
        func_001E4FE0(s, 2, 2, D_008711BC);
        func_001E4FC0(s, x);
    }
}
