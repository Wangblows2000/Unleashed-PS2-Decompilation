// Family template: `u8 r = func_@A0@(this->m@N0@); func_@A1@(this, arg); return r;` Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 func_@A0@(void* p);
extern "C" void func_@A1@(void* self, void* arg);
extern "C" u8 func_@SELF@(u8* self, void* arg) {
    u8 r = func_@A0@(*(void**)(self + @N0@));
    func_@A1@(self, arg);
    return r;
}
