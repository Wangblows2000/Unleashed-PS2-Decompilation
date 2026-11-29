#include "common.h"
extern "C" int func_0031FC00(void* p);
extern "C" int func_0031FB70(void* p, int* a, int* b, int* c, int* d, int* e);
extern "C" int func_002AF480(void* a, int b, int c, int d, int e, int f, int g, int h, int i);
extern "C" int func_002AF780(void* a, void* b, int c, int d, int e) {
    int v8c = 0, v88 = 0, v84 = 0, v80 = 1, v7c = 1;
    if (func_0031FC00(b)) {
        if (func_0031FB70(b, &v8c, &v88, &v84, &v80, &v7c))
            return func_002AF480(a, v8c, v88, v84 != 0, v80 != 0, v7c != 0, c, d, e);
    }
    return -1;
}
