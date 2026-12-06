#include "common.h"
extern "C" void func_00217220(void* p);
extern "C" void BasicString_AssignCStr(void* p, void* q);
extern "C" char D_007FDE50[];
extern "C" void func_00477DA0(char* self) {
    func_00217220(self + 0x10);
    BasicString_AssignCStr(self + 0x28, D_007FDE50);
    s32 i = 0;
    do {
        *(s32*)(self + i * 4 + 0x34) = 0;
        BasicString_AssignCStr(self + i * 12 + 0x40, D_007FDE50);
        i++;
    } while (i < 3);
    BasicString_AssignCStr(self + 0x64, D_007FDE50);
    BasicString_AssignCStr(self + 0x70, D_007FDE50);
    BasicString_AssignCStr(self + 0x7C, D_007FDE50);
    *(s32*)(self + 0x88) = 0;
    *(s32*)(self + 0x8C) = 0;
    *(u8*)(self + 0x90) = 0;
}
