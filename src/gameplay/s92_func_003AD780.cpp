#include "common.h"
struct O { char pad[0xC]; void* p; char pad2[0x628 - 0x10]; char m; };
extern "C" char D_007F0AD0[], D_007F0AE0[];
extern "C" s32 func_00216E60(void* m);
extern "C" void LoadNcpFilesFromArchive(void* p, int a);
extern "C" int func_003ADD20(O* o);
extern "C" void* func_00222FE0(void* p, void* s);
extern "C" void func_00216E00(void* m, void* v);
extern "C" void func_00216F00(void* m);
extern "C" void func_00217140(void* m);
extern "C" void func_00217220(void* m);
extern "C" void func_003AD780(O* o, int a) {
    if (func_00216E60(&o->m)) return;
    LoadNcpFilesFromArchive(o->p, a);
    if (!(u8)func_003ADD20(o)) {
        func_00216E00(&o->m, func_00222FE0(o->p, D_007F0AD0));
    } else {
        func_00216E00(&o->m, func_00222FE0(o->p, D_007F0AE0));
    }
    if (func_00216E60(&o->m)) {
        func_00216F00(&o->m);
        func_00217140(&o->m);
        func_00217220(&o->m);
    }
}
