#include "common.h"
extern "C" void func_00403A50(void* p, int a, int b, int c);
extern "C" void* D_008735EC;
struct S { int pad0; int cnt; int flag; int arr[0x40]; };
extern "C" int func_002FB100(S* s, int unused, int v) {
    int i;
    int idx = -1;
    for (i = 0; i < 0x40; i++) {
        if (s->arr[i] == v) { s->arr[i] = v; return i; }
        if (idx < 0 && s->arr[i] == 0) idx = i;
    }
    s->arr[idx] = v;
    s->cnt++;
    s->flag = 1;
    if (D_008735EC) func_00403A50(D_008735EC, 1, 1, -1);
    return idx;
}
