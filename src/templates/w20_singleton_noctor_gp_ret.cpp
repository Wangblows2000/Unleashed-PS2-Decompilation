// Family template: lazily registers a gp-resident object (no ctor call) with __register_global_object(obj, func_@A2@, node D_@A4@),
// sets guard D_@A1@, stores the object address in ptr D_@A0@ and returns the pointer. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_@A0@;
extern "C" s8 D_@A1@;
extern "C" u32 D_@A3@;
extern "C" u8 D_@A4@[];
extern "C" void func_@A2@(void* self, s32 flags);
extern "C" void* func_@SELF@() {
    if (!D_@A0@) {
        if (!D_@A1@) {
            __register_global_object(&D_@A3@, (void*)func_@A2@, D_@A4@);
            D_@A1@ = 1;
        }
        D_@A0@ = &D_@A3@;
    }
    return D_@A0@;
}
