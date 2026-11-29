#include "common.h"
extern "C" void func_0068E5D0(void* self);
extern "C" s32 func_00216E60(void* p);
extern "C" void func_00218440(void* p, f32 f);
extern "C" void func_0068E300(char* self, f32 f) {
    switch (*(s32*)(self + 0x30)) {
    case 0: break;
    case 1: func_0068E5D0(self); break;
    case 2:
        if (func_00216E60(*(void**)(self + 0x2C))) func_00218440(*(void**)(self + 0x2C), f);
        break;
    }
}
