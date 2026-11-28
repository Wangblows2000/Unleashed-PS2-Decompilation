#include "common.h"
extern "C" void func_002C3A60(void*);
extern "C" void func_002C3A50(void*);
extern "C" void func_006819D8(void*, int);
extern "C" int func_002C39D0(char* self, int x) {
    if (!x) return 0;
    if (*(int*)(self + 0x24) & 0x30) {
        func_002C3A60(self);
        func_006819D8(self + 0x154, x);
        return 1;
    } else {
        func_002C3A50(self);
        func_006819D8(self + 0x194, x);
        return 1;
    }
}
