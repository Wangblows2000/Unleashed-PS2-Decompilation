// Family template: lazily creates the singleton (ptr D_@A0@, guard D_@A1@, object D_@A2@, ctor func_@A3@, dtor func_@A4@, node D_@A5@)
// and calls func_@A6@(instance, o->w8, f != 0). Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_@A0@;
extern "C" s8 D_@A1@;
extern "C" u8 D_@A2@[];
extern "C" u8 D_@A5@[];
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self, s32 flags);
extern "C" void func_@A6@(void* o, int a, int b);
struct W20O_@SELF@ { u8 p[8]; int w8; };
extern "C" void func_@SELF@(W20O_@SELF@* o, int f) {
    if (!D_@A0@) {
        if (!D_@A1@) {
            func_@A3@(D_@A2@);
            __register_global_object(D_@A2@, (void*)func_@A4@, D_@A5@);
            D_@A1@ = 1;
        }
        D_@A0@ = D_@A2@;
    }
    func_@A6@(D_@A0@, o->w8, f != 0);
}
