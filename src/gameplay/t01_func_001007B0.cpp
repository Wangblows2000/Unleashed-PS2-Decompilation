#include "common.h"
struct V_001007B0 { int a; int n; int* d; };
extern "C" int* func_001007B0(V_001007B0* v, int* pos) {
    int* e = v->d + v->n;
    if (e - pos - 1 != 0) {
        int* src;
        int* dst;
        dst = pos;
        src = pos + 1;
        while (src < e) {
            *dst = *src;
            src++;
            dst++;
        }
    }
    v->n--;
    return pos;
}
