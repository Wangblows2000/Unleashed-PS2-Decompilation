// Family template: func_@A1@(&D_@A0@[i]) tail call (48-byte records). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19R_@SELF@ { u8 d[48]; };
extern W19R_@SELF@ D_@A0@[];
extern "C" void func_@A1@(W19R_@SELF@* r);
extern "C" void func_@SELF@(s32 i) {
    func_@A1@(&D_@A0@[i]);
}
