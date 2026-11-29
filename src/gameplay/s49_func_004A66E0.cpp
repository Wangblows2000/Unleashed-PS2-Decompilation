#include "common.h"
extern "C" char D_00801FB8[];
extern "C" int func_00681890(char*, char*);
extern "C" int func_0039CCF0(int, char*, char*, char*);
extern "C" void func_001FA490(char*, char*);
extern "C" void func_004A66E0(char* self, char* a1, char* a2) {
    if (*(int*)(self + 0x594) && func_00681890(a1, D_00801FB8) &&
        func_0039CCF0(*(int*)(self + 0x594), a1, a2, self + 0x4D0)) return;
    func_001FA490(a2, self + 0x4D0);
}
