// Family template (TENTATIVE): if func_@A0@(this): this->unk@N0@ = 1; if func_@A1@(this->unk@N1@, D_@A2@) then
// func_@A3@(this, D_@A2@) (D_@A2@ looks like a string; func_@A1@ a compare). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern const char D_@A2@[];
s32 func_@A0@(void* self);
s32 func_@A1@(void* a, const char* s);
void func_@A3@(void* self, const char* s);
}
extern "C" void func_@SELF@(u8* self) {
    if (func_@A0@(self)) {
        *(u32*)(self + @N0@) = 1;
        if (func_@A1@(*(void**)(self + @N1@), D_@A2@)) {
            func_@A3@(self, D_@A2@);
        }
    }
}
