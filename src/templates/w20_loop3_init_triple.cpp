// Family template: for (i = 0; i < 3; i++) { func_@A0@(self + @N0@ + i*16); func_@A1@(self + @N1@ + i*24);
// func_@A2@(self + @N2@ + i*32); } three parallel arrays of sub-objects being initialised. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
extern "C" void func_@A2@(void* p);
extern "C" void func_@SELF@(u8* self) {
    for (int i = 0; i < 3; i++) {
        func_@A0@(self + @N0@ + i * 16);
        func_@A1@(self + @N1@ + i * 24);
        func_@A2@(self + @N2@ + i * 32);
    }
}
