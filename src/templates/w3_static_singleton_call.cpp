// Family template: lazily constructs a static object D_@A2@ (constructor func_@A4@, guard byte D_@A1@ in $gp
// small data, destructor func_@A5@ registered via __register_global_object-like func_00539F80 with chain node
// D_@A3@), caches its address in the $gp pointer D_@A0@, then calls func_@A6@(instance, @N0@).
// Singleton accessor inlined into a caller; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern void* D_@A0@;
extern s8 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@[];
void func_@A4@(void* p);
void func_@A5@(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_@A6@(void* p, s32 v);
}
extern "C" void func_@SELF@() {
    if (!D_@A0@) {
        if (!D_@A1@) {
            func_@A4@(D_@A2@);
            func_00539F80(D_@A2@, (void*)func_@A5@, D_@A3@);
            D_@A1@ = 1;
        }
        D_@A0@ = D_@A2@;
    }
    func_@A6@(D_@A0@, @N0@);
}
