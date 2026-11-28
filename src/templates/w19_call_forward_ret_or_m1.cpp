// Family template: `r = func_@A0@(b, 1, c, self); return r ? r : -1;`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* b, s32 one, void* c, void* self);
extern "C" s32 func_@SELF@(void* self, void* b, void* c) {
    s32 r = func_@A0@(b, 1, c, self);
    return r ? r : -1;
}
