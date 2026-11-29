#include "common.h"
struct G { char pad[0x137C]; int arr[4]; int cnt; };
extern "C" G* D_008732D0;
extern "C" void func_002F8BC0(G*, int, int);
extern "C" void func_002F8A20(int a, int b) {
    int* t = 0;
    G* g = D_008732D0;
    int i = 0;
    goto test;
body:
    {
        int v = g->arr[i];
        if (v == 0 && t == 0) t = &g->arr[i];
        else if (v == a) { t = 0; goto done; }
    }
    i++;
test:
    if (i < 4) goto body;
done:
    if (t) {
        g->cnt++;
        *t = a;
    }
    func_002F8BC0(D_008732D0, a, b);
}
