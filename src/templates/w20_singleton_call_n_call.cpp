// Family template: lazily create a function-local-static singleton (ptr D_@A1@, object D_@A3@, ctor func_@A0@, dtor
// func_@A2@, guard D_@A4@, node D_@A5@), then call func_@A6@(instance, @N0@) and then func_@A7@(). Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_@A1@;
extern "C" void func_@A0@(void* self);
extern "C" void func_@A2@(void* self, s32 flags);
extern "C" u8 D_@A3@[];
extern "C" s8 D_@A4@;
extern "C" u8 D_@A5@[];
extern "C" void func_@A6@(void* self, s32 v);
extern "C" void func_@A7@();
extern "C" void func_@SELF@() {
    if (!D_@A1@) {
        if (!D_@A4@) {
            func_@A0@(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_@A2@, D_@A5@);
            D_@A4@ = 1;
        }
        D_@A1@ = D_@A3@;
    }
    func_@A6@(D_@A1@, @N0@);
    func_@A7@();
}
