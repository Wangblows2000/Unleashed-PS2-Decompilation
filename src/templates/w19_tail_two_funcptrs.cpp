// Family template: func_@A2@(func_@A0@, func_@A1@) tail call with two function addresses. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void);
extern "C" void func_@A1@(void);
extern "C" void func_@A2@(void (*a)(void), void (*b)(void));
extern "C" void func_@SELF@(void) {
    func_@A2@(func_@A0@, func_@A1@);
}
