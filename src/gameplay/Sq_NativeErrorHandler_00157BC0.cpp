#include "common.h"
typedef void (*F)(void*, char*, ...);
extern "C" F func_0011C840();
extern "C" int func_00119AD0(void*);
extern "C" int sq_getstring(void*, int, int*);
extern "C" void sqstd_printcallstack(void*);
extern char D_007AC870[];
extern char D_007AC890[];
extern "C" int Sq_NativeErrorHandler(void* a0) {
    F f = func_0011C840();
    if (f) {
        int loc = 0;
        if (func_00119AD0(a0) > 0) {
            if (sq_getstring(a0, 2, &loc) >= 0) f(a0, D_007AC870, loc);
            else f(a0, D_007AC890);
            sqstd_printcallstack(a0);
        }
    }
    return 0;
}
/* Sq_NativeErrorHandler was func_00157BC0 (address 0x00157BC0); evidence: analysis/naming/names.csv */
