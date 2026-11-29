#include "common.h"
struct S_000DB9B0 {
    char pad[0xFC];
    int* arr;
    u32 count;
    int cur;
    int f108;
    int f10C;
    int f110;
    int f114;
    int f118;
    int f11C;
    int f120;
    int valid(u32 i) { if (arr == 0) return 0; if (count <= i) return 0; return 1; }
};
extern "C" void func_000DB9B0(S_000DB9B0* p, u32 i) {
    if (p->valid(i)) {
        int e = p->arr[i];
        int c = p->cur;
        if (e == c) {
            p->cur = 0;
            p->f108 = 0;
            p->f10C = 0;
            p->f110 = 0;
            p->f114 = -1;
            p->f118 = 8;
            p->f120 = 0;
        }
        p->arr[i] = 0;
    }
}
