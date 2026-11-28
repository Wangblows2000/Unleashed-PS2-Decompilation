#include "common.h"
extern "C" char D_007F6910[];
extern "C" char D_007F6918[];
extern "C" char D_007F6920[];
extern "C" int func_00681890(char*, char*);
extern "C" int func_004056A0(int a, char* s) {
    if (func_00681890(s, D_007F6910) == 0) return 1;
    if (func_00681890(s, D_007F6918) == 0) return 2;
    if (func_00681890(s, D_007F6920) == 0) return 3;
    return 0;
}
