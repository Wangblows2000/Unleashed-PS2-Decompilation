#include "common.h"
struct It282BD0 { void* p; };
extern "C" void func_00282C20(char* s, It282BD0* it);
extern "C" void func_000FEA60(It282BD0* it);
extern "C" void func_00282BD0(char* s) {
    It282BD0 it;
    it.p = *(void**)(s + 0x60);
    while (it.p != s + 0x58) {
        func_00282C20(s, &it);
        func_000FEA60(&it);
    }
}
