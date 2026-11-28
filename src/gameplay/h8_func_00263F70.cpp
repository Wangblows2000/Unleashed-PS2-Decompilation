#include "common.h"
extern "C" void* func_00170A40(char* self);
extern "C" s32 func_0018E930(void* p);
extern "C" void func_002626F0(char* self);
extern "C" void func_00261190(char* self);
extern "C" void func_00263F70(char* self) {
    void* p = func_00170A40(self);
    if (func_0018E930(p) != 0) {
        func_002626F0(self);
    } else {
        func_00261190(self);
    }
}
