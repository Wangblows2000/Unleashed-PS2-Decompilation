#include "common.h"
extern "C" f32 func_002787D0(char* s);
extern "C" f32 func_00417940(char* s) {
    if (*(int*)(s + 0x590)) return *(f32*)(*(char**)(s + 0x594) + 0x110);
    return func_002787D0(s);
}
