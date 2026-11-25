// Family template: sets the small-data byte D_@A0@ to 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@;
extern "C" void func_@SELF@() {
    D_@A0@ = 1;
}
