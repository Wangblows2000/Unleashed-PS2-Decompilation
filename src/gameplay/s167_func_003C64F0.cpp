#include "common.h"
extern "C" int func_001F8160(void* p);
extern "C" void func_003C64F0(char* s, int a) {
    if (a) {
        if (func_001F8160(*(void**)(s + 0x1A8))) { s[0x294] = 2; s[0x295] = 0; }
        else { s[0x294] = 0; s[0x295] = 0; }
    }
}
