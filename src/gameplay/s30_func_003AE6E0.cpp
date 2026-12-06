#include "common.h"
extern "C" char D_007F0C58[], D_007F0C68[];
extern "C" int D_0087F7C4[];
extern "C" void LoadNcpFilesFromArchive(int h);
extern "C" int func_00222FE0(int h, void* s);
extern "C" void func_00216E00(void* m, int v);
extern "C" void func_00216F00(void* m);
extern "C" void func_00217140(void* m);
extern "C" void func_00217220(void* m);
struct S { char pad[0xC]; int h; char pad2[0x66C - 0x10]; char m[1]; };
extern "C" void func_003AE6E0(S* s) {
    LoadNcpFilesFromArchive(s->h);
    if (D_0087F7C4[0] == 0) {
        func_00216E00(s->m, func_00222FE0(s->h, D_007F0C58));
    } else {
        func_00216E00(s->m, func_00222FE0(s->h, D_007F0C68));
    }
    func_00216F00(s->m);
    func_00217140(s->m);
    func_00217220(s->m);
}
