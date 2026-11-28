// Family template: two inlined accessors of one function-local static object D_@A2@ (cached pointer D_@A0@, guard
// byte D_@A1@, constructor func_@A3@, destructor func_@A4@ registered through __register_global_object with
// chain node D_@A5@), each followed by `func_@A6@(obj, @N0@)` then `func_@A6@(obj, @N1@)`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_@A3@(void* obj);
extern "C" void func_@A4@(void* obj, s32 flags);
extern "C" void func_@A6@(void* obj, s32 v);
extern void* D_@A0@;
extern s8 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A5@[];
extern "C" void func_@SELF@(void) {
    if (!D_@A0@) {
        if (!D_@A1@) {
            func_@A3@(D_@A2@);
            __register_global_object(D_@A2@, (void*)func_@A4@, D_@A5@);
            D_@A1@ = 1;
        }
        D_@A0@ = D_@A2@;
    }
    func_@A6@(D_@A0@, @N0@);
    if (!D_@A0@) {
        if (!D_@A1@) {
            func_@A3@(D_@A2@);
            __register_global_object(D_@A2@, (void*)func_@A4@, D_@A5@);
            D_@A1@ = 1;
        }
        D_@A0@ = D_@A2@;
    }
    func_@A6@(D_@A0@, @N1@);
}
