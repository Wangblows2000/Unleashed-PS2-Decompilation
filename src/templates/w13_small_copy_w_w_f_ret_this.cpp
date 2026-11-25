// Family template: copies {word, word, float} from b to this and returns this (assignment operator, TENTATIVE).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13WWF {
    u32 a;
    u32 b;
    f32 c;
};
extern "C" W13WWF* func_@SELF@(W13WWF* self, W13WWF* o) {
    self->a = o->a;
    self->b = o->b;
    self->c = o->c;
    return self;
}
