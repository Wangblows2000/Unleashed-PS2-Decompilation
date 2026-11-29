#include "common.h"
extern "C" int func_0010D340(void*);
extern "C" int func_0010D300(void*);
extern "C" int func_00336510(void*);
extern "C" int func_003336F0(void*);
extern "C" int func_00333800(void*);
extern "C" int func_003338A0(void*);
extern "C" char D_0087F7B0[];
extern "C" int func_00333620(void* s) {
    if (func_0010D340(D_0087F7B0)) return func_00336510(s) ? 3 : 0;
    if (func_0010D300(D_0087F7B0)) return func_003336F0(s) ? 3 : 0;
    int n = 0;
    if (func_003336F0(s)) n++;
    if (func_00333800(s)) n++;
    if (func_003338A0(s)) n++;
    return n;
}
