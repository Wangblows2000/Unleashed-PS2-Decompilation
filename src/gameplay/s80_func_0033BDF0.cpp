#include "common.h"
extern "C" char D_007D5408[];
extern "C" void* D_00872CE8;
extern "C" void LoadNcpFilesFromArchive(void* a);
extern "C" void* func_00222FE0(void* a, void* b);
extern "C" void func_00216E00(void* a, void* b);
extern "C" int func_00216E60(void* a);
extern "C" void func_00216F00(void* a);
extern "C" void func_00217140(void* a);
extern "C" void func_00217220(void* a);
extern "C" void func_000EFA20(void* a, int b);
struct Obj { char pad[0x4C]; u8 f0 : 1; u8 f1 : 1; };
extern "C" void func_0033BDF0(char* self) {
    LoadNcpFilesFromArchive(self + 0x150);
    func_00216E00(self + 0x1D8, func_00222FE0(self + 0x150, D_007D5408));
    if (!func_00216E60(self + 0x1D8)) {
        func_000EFA20(D_00872CE8, 3);
        ((Obj*)self)->f0 = 1;
    } else if (func_00216E60(self + 0x1D8)) {
        func_00216F00(self + 0x1D8);
        func_00217140(self + 0x1D8);
        func_00217220(self + 0x1D8);
    }
}
