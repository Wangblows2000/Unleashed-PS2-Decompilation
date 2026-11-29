#include "common.h"
extern "C" {
void func_005182E0(void*, int);
struct V3_116 { f32 x, y, z; };
struct S116P {
    char pad[0x210]; int n; int a[0x20]; int b[0x20]; int c[0x20]; V3_116 v[0x20];
};
void func_00508CC0(S116P* s, int a1, int a2, int a3, V3_116* pv, int t1) {
    V3_116 l = *pv;
    if (s->n < 0x20 && a2 != 0) {
        s->a[s->n] = a1;
        s->b[s->n] = a2;
        s->c[s->n] = a3;
        s->v[s->n] = l;
        if (t1) func_005182E0((char*)s + 0x520, t1);
        s->n++;
    }
}
}
