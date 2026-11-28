// Family template: func_@A0@(*(void**)(self+@N0@))->unk@N1@ = self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    *(u8**)(func_@A0@(*(void**)(self + @N0@)) + @N1@) = self;
}
