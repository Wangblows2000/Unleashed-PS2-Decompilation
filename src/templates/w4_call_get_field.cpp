// Family template: `return func_@A0@()->field_@N0@;` -- calls a no-argument accessor (typically a
// singleton/instance getter) and returns a 32-bit field of the returned object. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W4Obj_@SELF@ {
    u8 unk0[@N0@];
    s32 unk_field;
};
extern "C" W4Obj_@SELF@* func_@A0@(void);
extern "C" s32 func_@SELF@(void) {
    return func_@A0@()->unk_field;
}
