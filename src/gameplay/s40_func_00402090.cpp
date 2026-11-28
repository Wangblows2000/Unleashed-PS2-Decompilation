#include "common.h"
extern "C" int func_001F8410(void*);
extern "C" f32 func_00402790(void*);
extern "C" f32 func_00402760(void*);
extern "C" void func_00402090(char* s) {
    if (func_001F8410(s)) {
        *(f32*)(s + 0x224) = func_00402790(s);
        *(f32*)(s + 0x228) = *(f32*)(s + 0x224) * func_00402760(s);
    } else {
        *(f32*)(s + 0x224) = 1.0f;
        *(f32*)(s + 0x228) = func_00402760(s);
    }
    *(u8*)(s + 0x220) = *(int*)(s + 0x1A0);
}
