// Family template: if (o->w40 != 1) { lazily create the singleton (ptr D_@A0@, guard D_@A1@, object D_@A2@, ctor func_@A3@, dtor func_@A4@,
// node D_@A5@); func_@A6@(instance->w8, 9, 0); o->w40 = 0; } with the state word at +0xA040 (literal). Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_@A0@;
extern "C" s8 D_@A1@;
extern "C" u8 D_@A2@[];
extern "C" u8 D_@A5@[];
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self, s32 flags);
extern "C" void func_@A6@(void* p, int a, int b);
struct W20S_@SELF@ { u8 p[8]; void* w8; };
struct W20O_@SELF@ { u8 p[0xA040]; int w40; };
extern "C" void func_@SELF@(W20O_@SELF@* o) {
    if (o->w40 != 1) {
        if (!D_@A0@) {
            if (!D_@A1@) {
                func_@A3@(D_@A2@);
                __register_global_object(D_@A2@, (void*)func_@A4@, D_@A5@);
                D_@A1@ = 1;
            }
            D_@A0@ = D_@A2@;
        }
        func_@A6@(((W20S_@SELF@*)D_@A0@)->w8, 9, 0);
        o->w40 = 0;
    }
}
