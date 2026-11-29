#include "common.h"
extern "C" void func_00343A90(char*, int);
extern "C" void func_003432D0(char*);
extern "C" int func_000FD610(char*);
extern "C" void func_000FD190(char*);
extern "C" void func_004AFE50(char* self) {
    *(u8*)(self + 0x615) = 0;
    if (*(char**)(self + 0x284)) {
        func_00343A90(*(char**)(self + 0x284), 0);
        func_003432D0(*(char**)(self + 0x284));
        *(u16*)(*(char**)(self + 0x284) + 4) |= 1;
        *(int*)(self + 0x284) = 0;
    }
    if (func_000FD610(self + 0x258)) func_000FD190(self + 0x258);
}
