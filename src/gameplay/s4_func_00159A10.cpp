#include "common.h"
extern "C" int sq_getinteger(void*, int, int*);
extern "C" int sq_throwerror(void*, void*);
extern "C" void func_00680470(int);
extern "C" char D_007ACC08[];
extern "C" int func_00159A10(void* a) {
    int v;
    if (!sq_getinteger(a, 2, &v)) return sq_throwerror(a, D_007ACC08);
    func_00680470(v);
    return 0;
}
