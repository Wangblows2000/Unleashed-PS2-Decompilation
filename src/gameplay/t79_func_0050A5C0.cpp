#include "common.h"
extern "C" char D_00816588[];
struct S { char pad0[0xC]; void* mC; char pad1[0x6B0 - 0x10]; char m6B0[0x6C8 - 0x6B0]; void* m6C8; char m6CC[4]; };
extern "C" s32 func_0050A6C0(S* s, void* a);
extern "C" void* func_00364F90();
extern "C" s32 func_003653E0(void* p);
extern "C" void HeapStack_Push(s32 n);
extern "C" void LoadNcpFilesFromArchive(void* p, void* a);
extern "C" void HeapStack_Pop();
extern "C" void* func_00222FE0(void* p, char* n);
extern "C" void func_00216E00(void* p, void* v);
extern "C" void func_00216F00(void* p);
extern "C" void func_00217140(void* p);
extern "C" void func_00217220(void* p);
extern "C" void func_002172B0(void* p);
extern "C" void func_00345A40(void* p, void* q);
extern "C" void func_00514830(S* s, void* a);
extern "C" void func_00510FD0(S* s);
extern "C" void func_000FD190(void* a);
extern "C" void func_0050A5C0(S* s, void* a) {
    if (func_0050A6C0(s, a)) return;
    if (func_003653E0(func_00364F90()) == 3) {
        HeapStack_Push(6);
        LoadNcpFilesFromArchive(s->mC, a);
        HeapStack_Pop();
    } else {
        LoadNcpFilesFromArchive(s->mC, a);
    }
    func_00216E00(s->m6B0, func_00222FE0(s->mC, D_00816588));
    func_00216F00(s->m6B0);
    func_00217140(s->m6B0);
    func_00217220(s->m6B0);
    func_002172B0(s->m6B0);
    func_00345A40(s->m6C8, s->m6CC);
    func_00514830(s, a);
    func_00510FD0(s);
    if (func_003653E0(func_00364F90()) == 3) func_000FD190(a);
}
