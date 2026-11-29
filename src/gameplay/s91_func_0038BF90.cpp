#include "common.h"
struct Q91 { u32 idx; u32 mode; int val; };
extern "C" int D_00890D60[];
extern "C" int func_0038BF90(void* self, Q91* q) {
    int r = 0;
    int v = q->val;
    int* p = &D_00890D60[q->idx];
    switch (q->mode) {
    case 0: if (*p == v) r = 1; break;
    case 1: if (v < *p) r = 1; break;
    case 2: if (*p < v) r = 1; break;
    case 3: if (*p >= v) r = 1; break;
    case 4: if (*p <= v) r = 1; break;
    case 5: if (*p != v) r = 1; break;
    }
    return r;
}
