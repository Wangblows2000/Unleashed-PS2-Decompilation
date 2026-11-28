#include "common.h"
extern "C" int func_00681AF0(char*);
extern "C" int func_00681DD8(char*, char*, int);
extern "C" int func_00111EA0(char* a, char* b) {
    int n = func_00681AF0(b);
    while (*a) {
        if (!func_00681DD8(a, b, n)) return 1;
        a++;
    }
    return 0;
}
