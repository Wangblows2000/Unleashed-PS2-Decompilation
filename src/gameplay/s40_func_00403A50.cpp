#include "common.h"
struct S { char pad[0x8C]; int a, b, c, d; };
extern "C" void func_00403A50(S* s, int a1, int a2, int a3) {
    if (s->a == a1 && s->b == a3) return;
    if (a2 != 0 && s->c >= a2) return;
    int m = s->d;
    if (m > 0 && m < 3 && s->c == 0) return;
    if (a3 == 2) a1 = 0;
    s->a = a1;
    s->b = a3;
    s->c = a2;
    s->d = 3;
}
