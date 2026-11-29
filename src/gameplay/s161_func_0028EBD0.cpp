#include "common.h"
extern "C" s32 func_0028F180();
extern "C" void func_0028EBD0(char* s) {
    if (*(s32*)(s + 0x1C) == 0 || *(s32*)(s + 0x18) == 0) {
        *(s32*)(s + 0x18) = func_0028F180();
        *(s32*)(s + 0x1C) = func_0028F180();
    }
}
