#include "common.h"
extern "C" void sq_getstring(void*, int, int*);
extern "C" int func_0015BE80(int, int*);
extern "C" int sq_throwerror(void*, int);
extern "C" void sq_setinstanceup(void*, int, int);
extern "C" void sq_setreleasehook(void*, int, void*);
extern "C" void func_0015DB80();
extern "C" int _regexp_constructor(void* a0) {
    int q, p;
    sq_getstring(a0, 2, &p);
    int r = func_0015BE80(p, &q);
    if (r == 0) return sq_throwerror(a0, q);
    sq_setinstanceup(a0, 1, r);
    sq_setreleasehook(a0, 1, (void*)func_0015DB80);
    return 0;
}
/* _regexp_constructor was func_0015DF80 (address 0x0015DF80); evidence: analysis/naming/names.csv */
