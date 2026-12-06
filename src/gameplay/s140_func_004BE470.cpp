#include "common.h"
extern "C" int func_004BE5E0(void*);
extern "C" void* func_00364F90();
extern "C" int func_003653E0(void*);
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void LoadNcpFilesFromArchive(void*, void*);
extern "C" void* func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, void*);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void func_00345A40(void*, void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_000FD190(void*);
extern "C" char D_00803320[];
extern "C" char D_00803338[];
extern "C" void* D_00803310[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004BE470(char* s, void* a) {
    if (func_004BE5E0(s)) return;
    if (func_003653E0(func_00364F90()) == 3) {
        HeapStack_Push(6);
        LoadNcpFilesFromArchive(*(void**)(s + 0xC), a);
        HeapStack_Pop();
    } else {
        LoadNcpFilesFromArchive(*(void**)(s + 0xC), a);
    }
    func_00216E00(s + 0x724, func_00222FE0(*(void**)(s + 0xC), D_00803320));
    func_00216F00(s + 0x724);
    func_00217140(s + 0x724);
    func_00217220(s + 0x724);
    func_00345A40(*(void**)(s + 0x73C), s + 0x740);
    unsigned i = 0;
    do {
        void* q = D_00803310[i];
        CSDLIB_RCPtr_CSDLIB_CScene o(s + 0x724, q, D_00803338);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
        func_002178B0(s + 0x724, q);
        i++;
    } while (i < 4);
    if (func_003653E0(func_00364F90()) == 3) func_000FD190(a);
    *(int*)(s + 0x174) = -999;
    *(int*)(s + 0x178) = -999;
}
