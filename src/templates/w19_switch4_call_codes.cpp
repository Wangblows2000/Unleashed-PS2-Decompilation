// Family template: o = f(); switch (k) { case 1..4: g(o, N0..N3); break; }  (self unused). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void func_@A1@(void* o, s32 k);
extern "C" void func_@SELF@(void* self, s32 k) {
    void* o = func_@A0@();
    switch (k) {
    case 1: func_@A1@(o, @N0@); break;
    case 2: func_@A1@(o, @N1@); break;
    case 3: func_@A1@(o, @N2@); break;
    case 4: func_@A1@(o, @N3@); break;
    }
}
