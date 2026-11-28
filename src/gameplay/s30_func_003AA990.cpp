#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" int D_0087F7C4[];
extern "C" int func_0010D330(void*);
extern "C" void func_003AA600(void* a, void* b);
extern "C" void func_003A9EC0(void* a, void* b, int c);
extern "C" void func_003AA990(void* a, void* b) {
    if (func_0010D330(D_0087F7B0)) {
        func_003AA600(a, b);
    } else if (D_0087F7C4[0] == 0) {
        func_003A9EC0(a, b, 0);
    } else {
        func_003A9EC0(a, b, 1);
    }
}
