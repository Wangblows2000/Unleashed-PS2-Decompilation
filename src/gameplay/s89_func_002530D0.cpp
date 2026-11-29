#include "common.h"
extern "C" {
extern s8 D_00872CEC;
extern void* D_00873234;
extern char D_0087C600[];
void func_002AF3C0(void*);
void func_00539F80(void*, void*, void*);
void func_002AFBD0(void*, int);
void func_002AF400();
extern char D_00880FE0[];
static inline void* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00880FE0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
struct S { int pad; int a[5]; };
void func_002530D0(S* s) {
    for (int i = 0; i < 4; i++) {
        int* p = &s->a[i];
        if (*p >= 0) {
            func_002AFBD0(inst(), *p);
            *p = -1;
        }
    }
    if (s->a[4] >= 0) {
        func_002AFBD0(inst(), s->a[4]);
        s->a[4] = -1;
    }
}
}
