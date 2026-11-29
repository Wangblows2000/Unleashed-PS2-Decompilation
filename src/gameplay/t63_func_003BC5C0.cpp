#include "common.h"
struct S { int max; int target; int cur; u8 wrapped; };
extern "C" int func_003BC5C0(S* s) {
    int cur = s->cur;
    int t = s->target;
    if (t < cur) {
        if (cur + 1 < s->max) { s->cur = cur + 1; return 1; }
        s->cur = 0;
        s->wrapped = 1;
        return 1;
    }
    if (cur < t) {
        if (cur + 1 <= t) {
            s->cur = cur + 1;
            return 1;
        }
    } else if (!s->wrapped) {
        if (cur + 1 < s->max) { s->cur = cur + 1; return 1; }
        s->cur = 0;
        s->wrapped = 1;
        return 1;
    }
    return 0;
}
