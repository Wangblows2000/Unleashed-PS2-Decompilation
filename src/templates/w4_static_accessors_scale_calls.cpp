// Family template: func_000E1A70(func_@A0@(), K); func_@A1@(this); func_000E5140(func_@A2@(), K);
// func_@A3@(this); where K is the 1.0f constant D_008709A8 in small data and func_@A0@ / func_@A2@ are
// accessors of shared static objects (see w4_two_cached_statics_then_query). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_STATIC_ACCESSORS_SCALE
#define DEF_W4_STATIC_ACCESSORS_SCALE
extern "C" void func_000E1A70(void* obj, f32 v);
extern "C" void func_000E5140(void* obj, f32 v);
extern f32 D_008709A8; /* 1.0f constant in small data */
#endif
extern "C" void* func_@A0@(void);
extern "C" void func_@A1@(void* self);
extern "C" void* func_@A2@(void);
extern "C" void func_@A3@(void* self);
extern "C" void func_@SELF@(void* self) {
    func_000E1A70(func_@A0@(), D_008709A8);
    func_@A1@(self);
    func_000E5140(func_@A2@(), D_008709A8);
    func_@A3@(self);
}
