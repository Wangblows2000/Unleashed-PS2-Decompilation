#include "common.h"
extern "C" char D_007F0F90[], D_007EFEC0[];
extern "C" void LoadNcpFilesFromArchive(int h);
extern "C" int func_00222FE0(int h, void* s);
extern "C" void func_00216E00(void* m, int v);
extern "C" void func_00216F00(void* m);
extern "C" void func_00217140(void* m);
extern "C" void func_00217220(void* m);
struct S { char pad[0xC]; int h; char pad2[0x878 - 0x10]; char* cur; char pad3[0xAC8 - 0x87C]; char m1[0xB6C - 0xAC8]; char m2[1]; };
extern "C" void func_003B1650(S* s, int a, int b) {
    LoadNcpFilesFromArchive(s->h);
    if (b == 0) {
        func_00216E00(s->m1, func_00222FE0(s->h, D_007F0F90));
        s->cur = s->m1;
    } else {
        func_00216E00(s->m2, func_00222FE0(s->h, D_007EFEC0));
        s->cur = s->m2;
    }
    func_00216F00(s->cur);
    func_00217140(s->cur);
    func_00217220(s->cur);
}
