// Family template: returns the word at +@N0@ of the object pointed to by the small-data pointer D_@A0@
// (gp-relative load, then member load). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13SdataObj_@SELF@ {
    u8 unk0[@N0@];
    u32 unkN0;
};
extern W13SdataObj_@SELF@* D_@A0@;
extern "C" u32 func_@SELF@() {
    return D_@A0@->unkN0;
}
