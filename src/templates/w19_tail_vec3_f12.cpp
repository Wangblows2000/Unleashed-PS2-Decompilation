// Family template: `return func_@A0@(self, self, v->x, v->y, v->z)` tail call. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19V3_@SELF@ { f32 x, y, z; };
extern "C" void* func_@A0@(void* a, void* self, f32 x, f32 y, f32 z);
extern "C" void* func_@SELF@(void* self, W19V3_@SELF@* v) {
    return func_@A0@(self, self, v->x, v->y, v->z);
}
