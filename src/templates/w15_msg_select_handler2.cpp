// Family template: message handler that forwards (self, msg) to func_@A0@ when the word msg+0x10 is set and to
// func_@A1@ otherwise; returns 1. Hand-written from ENM_DAY 0x008DBD40; roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, u8* msg);
extern "C" void func_@A1@(void* self, u8* msg);
extern "C" s32 func_@SELF@(void* self, u8* msg) {
    if (*(u32*)(msg + 0x10)) {
        func_@A0@(self, msg);
    } else {
        func_@A1@(self, msg);
    }
    return 1;
}
