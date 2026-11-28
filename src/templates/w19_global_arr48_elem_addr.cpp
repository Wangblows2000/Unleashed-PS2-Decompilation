// Family template: returns &D_@A0@[i] for 48-byte records (global array outside small data). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19R_@SELF@ { u8 d[48]; };
extern W19R_@SELF@ D_@A0@[];
extern "C" W19R_@SELF@* func_@SELF@(s32 i) {
    return &D_@A0@[i];
}
