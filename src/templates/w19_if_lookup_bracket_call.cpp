// Family template: if (func_@A0@(self->h)) { func_@A1@(); func_@A2@(func_@A0@(self->h)); func_@A3@(); } with h at offset N0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19S_@SELF@ { u8 pad[@N0@]; void* h; };
extern "C" void* func_@A0@(void* h);
extern "C" void func_@A1@();
extern "C" void func_@A2@(void* p);
extern "C" void func_@A3@();
extern "C" void func_@SELF@(W19S_@SELF@* self) {
    if (func_@A0@(self->h)) {
        func_@A1@();
        func_@A2@(func_@A0@(self->h));
        func_@A3@();
    }
}
