#include "common.h"
extern "C" s32 func_004C7B50(void* self);
extern "C" void func_004C7480(void* self, s32 f);
extern "C" void func_004C7560(void* self);
extern "C" void func_004C7BB0(void* self);
extern "C" void func_004C7350(void* self) {
    if (func_004C7B50(self) != 0) {
        func_004C7480(self, 1);
        func_004C7560(self);
        func_004C7BB0(self);
    } else {
        func_004C7480(self, 0);
    }
}
