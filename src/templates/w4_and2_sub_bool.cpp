// Family template: `if (func_@A0@(this+@N0@) && func_@A1@(this+@N0@)) return true; return false;` -- two
// bool predicates on the same embedded sub-object. Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@A0@(void* a);
extern "C" bool func_@A1@(void* a);
extern "C" bool func_@SELF@(u8* self) {
    if (func_@A0@(self + @N0@) && func_@A1@(self + @N0@)) {
        return true;
    }
    return false;
}
