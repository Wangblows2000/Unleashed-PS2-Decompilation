// Family template: `func_@A1@(this, func_@A0@(arg));` -- convert/look up the argument, then pass the
// result to a member-style call on this. Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* arg);
extern "C" void func_@A1@(void* self, void* v);
extern "C" void func_@SELF@(void* self, void* arg) {
    func_@A1@(self, func_@A0@(arg));
}
