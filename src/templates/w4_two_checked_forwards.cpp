// Family template: for the member at this+@N0@: `if (func_@A0@(m, 0)) func_@A1@(func_@A0@(m, 0));
// if (func_@A2@(m)) func_@A3@(func_@A2@(m));` Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* m, s32 i);
extern "C" void func_@A1@(void* p);
extern "C" void* func_@A2@(void* m);
extern "C" void func_@A3@(void* p);
extern "C" void func_@SELF@(u8* self) {
    if (func_@A0@(*(void**)(self + @N0@), 0)) {
        func_@A1@(func_@A0@(*(void**)(self + @N0@), 0));
    }
    if (func_@A2@(*(void**)(self + @N0@))) {
        func_@A3@(func_@A2@(*(void**)(self + @N0@)));
    }
}
