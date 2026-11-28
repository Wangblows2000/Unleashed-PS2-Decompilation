#include "common.h"
struct R { int cap; int head; int tail; u8 full; };
extern "C" int func_003BC930(R* r) {
    int t = r->tail;
    int h = r->head;
    int n;
    if (h < t) {
        n = t - h;
    } else if (t < h) {
        n = t + (r->cap - h);
    } else if (r->full && h == t) {
        n = t + (r->cap - h);
    } else {
        n = 0;
    }
    return r->cap == n;
}
