#include "common.h"
extern "C" char D_00880000[];
extern "C" char D_0087F7B0[];
extern "C" int D_0087F7C4[];
extern "C" char D_007D5370[];
extern "C" char D_007D5380[];
extern "C" char D_007D5390[];
extern "C" char D_007D53A0[];
extern "C" void LoadNcpFilesFromArchive(void* a);
extern "C" int func_0010D340(void* a);
extern "C" void* func_00222FE0(void* a, void* b);
extern "C" void func_00216E00(void* a, void* b);
extern "C" int func_00216E60(void* a);
extern "C" void func_00216F00(void* a);
extern "C" void func_00217140(void* a);
extern "C" void func_00217220(void* a);
extern "C" void func_0033BAD0(char* self) {
    LoadNcpFilesFromArchive(self + 0x150);
    if (func_0010D340(D_0087F7B0)) {
        if (D_0087F7C4[0] == 0) func_00216E00(self + 0x18C, func_00222FE0(self + 0x150, D_007D5370));
        else func_00216E00(self + 0x18C, func_00222FE0(self + 0x150, D_007D5380));
    } else {
        if (D_0087F7C4[0] == 0) func_00216E00(self + 0x18C, func_00222FE0(self + 0x150, D_007D5390));
        else func_00216E00(self + 0x18C, func_00222FE0(self + 0x150, D_007D53A0));
    }
    if (func_00216E60(self + 0x18C)) {
        func_00216F00(self + 0x18C);
        func_00217140(self + 0x18C);
        func_00217220(self + 0x18C);
    }
}
