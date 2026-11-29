#include "common.h"
extern "C" int func_004BE310(char*);
extern "C" int func_004BEF50(char*);
extern "C" int func_004BF0D0(char*);
extern "C" int func_004BE2A0(char* self) {
    if (!func_004BE310(self)) return -1;
    if (func_004BEF50(*(char**)(self + 0x50))) return -1;
    if (func_004BF0D0(*(char**)(self + 0x50))) return -1;
    return *(int*)(*(char**)(self + 0x50) + 0x170);
}
