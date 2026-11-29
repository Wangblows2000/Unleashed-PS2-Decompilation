#include "common.h"
extern "C" int func_00420340();
extern "C" int func_00420540(int);
extern "C" int func_0041FC00(int);
extern "C" int func_0041FC70(int);
extern "C" int func_0041FCE0(int);
extern "C" int func_0041FD50(int);
extern "C" s16 func_004B5820(char* s) {
    int v = *(s16*)(s + 0x678);
    s16 r;
    if (v == 0) r = func_0041FC00(func_00420540(func_00420340()));
    else if (v == 1) r = func_0041FC70(func_00420540(func_00420340()));
    else if (v == 2) r = func_0041FCE0(func_00420540(func_00420340()));
    else if (v == 3) r = func_0041FD50(func_00420540(func_00420340()));
    else r = 0;
    return r;
}
