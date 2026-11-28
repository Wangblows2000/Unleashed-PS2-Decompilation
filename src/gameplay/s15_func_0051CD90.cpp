#include "common.h"
struct S { int w0; int w4; int w8; int wC; };
extern "C" void func_0051CD90(S* s) {
    if (s->w4 != 0) {
        s->wC -= 0x40;
        s->w4 -= 1;
    }
}
