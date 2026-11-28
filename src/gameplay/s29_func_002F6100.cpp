#include "common.h"
extern "C" int func_00681890(void*, void*);
extern "C" void* func_002F6100(char* p, void* k) {
    for (int i = 0; i < *(int*)(p + 0x3B4); i++) {
        int j = i * 0x24;
        if (!func_00681890(*(char**)(p + 0x3B0) + j, k)) return *(char**)(p + 0x3B0) + j;
    }
    return 0;
}
