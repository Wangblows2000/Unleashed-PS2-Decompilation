#include "common.h"
extern "C" void func_002C5620(void*);
extern "C" void func_002C6A50();
extern "C" void func_002C5170(char* p) {
    char* q = p + 0x28;
    for (int i = 0; i < 0x30; i++) { func_002C5620(q); q += 0x3C; }
    func_002C6A50();
}
