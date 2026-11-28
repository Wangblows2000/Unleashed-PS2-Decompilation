// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, f32);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" void* func_@SELF@(f32 pf0) {
    *(f32*)D_@A2@ = pf0;
    return func_@A0@((void*)506, (void*)D_@A1@, (void*)2, pf0);
}
