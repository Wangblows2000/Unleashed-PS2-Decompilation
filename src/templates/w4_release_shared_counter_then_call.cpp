// Family template: w4_release_shared_counter followed by func_@A4@(this): drop one reference (byte flag at
// this+@N0@, small-data counter D_@A0@; at zero call func_@A3@(&D_@A2@) and clear D_@A1@), then call
// func_@A4@(this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A3@(void* obj);
extern "C" void func_@A4@(void* self);
extern s32 D_@A0@;
extern u8 D_@A1@;
extern u8 D_@A2@[];
extern "C" void func_@SELF@(u8* self) {
    if (self[@N0@]) {
        if (D_@A0@ > 0) {
            if (--D_@A0@ == 0) {
                func_@A3@(D_@A2@);
                D_@A1@ = 0;
            }
            self[@N0@] = 0;
        }
    }
    func_@A4@(self);
}
