// Family template: accessor returning a function-local static object constructed from one constant pointer
// argument (string/data D_@A1@) by func_@A0@, its destructor func_@A2@ registered with
// __register_global_object(obj, dtor, node) on first use. The original is a C++ function-local static
// (`static T obj(D_@A1@); return &obj;`); here the compiler-generated guard byte (small data D_@A4@),
// object (D_@A3@) and 12-byte destructor-chain node (D_@A5@) are written out explicitly with
// address-based names, because the class is unknown. Same code; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_@A0@(void* self, const void* arg);
extern "C" void func_@A2@(void* self, s32 flags);
extern u8 D_@A1@[];
extern u8 D_@A3@[];
extern s8 D_@A4@;
extern u8 D_@A5@[];
extern "C" void* func_@SELF@(void) {
    if (!D_@A4@) {
        func_@A0@(D_@A3@, D_@A1@);
        __register_global_object(D_@A3@, (void*)func_@A2@, D_@A5@);
        D_@A4@ = 1;
    }
    return D_@A3@;
}
