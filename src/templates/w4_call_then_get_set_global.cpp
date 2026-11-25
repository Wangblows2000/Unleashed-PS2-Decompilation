// Family template: `func_@A0@(); func_@A2@(&D_@A1@, func_@A3@(&D_@A1@));` Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void);
extern "C" void* func_@A3@(void* obj);
extern "C" void func_@A2@(void* obj, void* v);
extern u8 D_@A1@[];
extern "C" void func_@SELF@(void) {
    func_@A0@();
    func_@A2@(D_@A1@, func_@A3@(D_@A1@));
}
