// Family template: returns the address of the data object D_@A0@ (lui/addiu; often a string or a static table,
// TENTATIVE). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" char D_@A0@[];
extern "C" char* func_@SELF@() {
    return D_@A0@;
}
