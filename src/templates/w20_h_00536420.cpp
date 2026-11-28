// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void* func_@SELF@(void* p0) {
    f32 f1 = *(f32*)((u8*)(void*)((u32)(void*)D_@A3@ + (u32)(void*)((u32)(void*)((u32)p0 & 255) << 2)) + 0);
    *(f32*)D_@A2@ = f1;
    return func_@A0@((void*)506, (void*)D_@A1@, (void*)2);
}
