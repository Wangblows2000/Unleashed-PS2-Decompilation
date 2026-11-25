// Family template: clears the word at +0 and stores -1 in the s16 fields at +4 and +6. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13WordS16x2 {
    u32 a;
    s16 b;
    s16 c;
};
extern "C" void func_@SELF@(W13WordS16x2* self) {
    self->a = 0;
    self->b = -1;
    self->c = -1;
}
