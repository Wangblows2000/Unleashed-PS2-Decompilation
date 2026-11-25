// Family template: func_@A0@(this); func_@A1@(this); func_@A2@(this); (callees may coincide).
// Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_FUNC_@A0@
#define DEF_FUNC_@A0@
extern "C" void func_@A0@(void* a);
#endif
#ifndef DEF_FUNC_@A1@
#define DEF_FUNC_@A1@
extern "C" void func_@A1@(void* a);
#endif
#ifndef DEF_FUNC_@A2@
#define DEF_FUNC_@A2@
extern "C" void func_@A2@(void* a);
#endif
extern "C" void func_@SELF@(void* self) {
    func_@A0@(self);
    func_@A1@(self);
    func_@A2@(self);
}
