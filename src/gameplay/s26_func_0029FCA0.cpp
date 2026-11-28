#include "common.h"
extern "C" void func_000D9530(void*);
extern "C" void func_0029ED00(void*, int);
extern "C" int** D_00872D68;
extern "C" void func_0029FCA0(char* a0) {
    u8* s0 = *(u8**)(a0 + 0x110);
    if (s0[6]) {
        if (s0[7]) {
            int x = *D_00872D68 ? **D_00872D68 : 0;
            if (x) {
                func_000D9530(s0 + 0x160);
                func_0029ED00(s0, 0x301);
                func_0029ED00(s0, 0x304);
            }
        }
    }
}
