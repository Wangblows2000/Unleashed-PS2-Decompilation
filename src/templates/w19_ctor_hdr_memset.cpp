// Family template: self[0] = 0; self[1] = -1; self[2] = 0; self[3] = 0; self[4] = 0; func_@A0@(self + 5, 0, @N0@).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v, s32 n);
extern "C" void func_@SELF@(s32* self) {
    self[0] = 0;
    self[1] = -1;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    func_@A0@(self + 5, 0, @N0@);
}
