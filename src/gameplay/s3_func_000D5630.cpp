#include "common.h"
struct R { char p[0x34]; int n; };
struct S { char p[8]; R* r; int cap; int cur; int mx; };
extern "C" R* func_000D5630(S* s) {
    if (s->cur >= s->cap) return 0;
    R* r = s->r;
    s->r = (R*)r->n;
    int c = s->cur + 1;
    s->cur = c;
    int m = s->mx;
    s->mx = (m < c) ? c : m;
    return r;
}
