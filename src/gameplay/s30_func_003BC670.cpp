#include "common.h"
struct R { int cap; int head; int tail; u8 full; };
extern "C" int func_003BC670(R* r) {
    int t = r->tail;
    int h = r->head;
    if (h < t) {
        r->head = h + 1;
        return 1;
    }
    if (t < h) {
        h = h + 1;
        r->head = h;
        if (h == r->cap) { r->head = 0; r->full = 0; }
        return 1;
    }
    if (r->full) {
        h = h + 1;
        r->head = h;
        if (h == r->cap) { r->head = 0; r->full = 0; }
        return 1;
    }
    return 0;
}
