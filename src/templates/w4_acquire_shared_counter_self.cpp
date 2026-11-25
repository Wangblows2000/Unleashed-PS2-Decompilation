// Family template: on first use (small-data byte D_@A1@ clear) initialise the shared global object D_@A2@
// with func_@A3@ and register it with func_@A4@(this, &D_@A2@), then set D_@A1@. If this object's byte flag
// at this+@N0@ is clear, set it and increment the small-data counter D_@A0@. Finally forward
// (this, arg, &D_@A2@) to func_@A5@. Variant of w3_acquire_flag_counter that forwards this itself.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A3@(void* obj);
extern "C" void func_@A4@(void* self, void* obj);
extern "C" void func_@A5@(void* self, void* arg, void* obj);
extern s32 D_@A0@;
extern u8 D_@A1@;
extern u8 D_@A2@[];
extern "C" void func_@SELF@(u8* self, void* arg) {
    if (!D_@A1@) {
        func_@A3@(D_@A2@);
        func_@A4@(self, D_@A2@);
        D_@A1@ = 1;
    }
    void* obj = D_@A2@;
    if (!self[@N0@]) {
        self[@N0@] = 1;
        D_@A0@++;
    }
    func_@A5@(self, arg, obj);
}
