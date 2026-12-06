#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00216C70 { public: char pad[0x18]; CC_00216C70(); };
extern "C" void LoadNcpFilesFromArchive(void* a, void* b);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void* a, int b);
extern "C" void* func_00222FE0(void* a, void* b);
extern "C" void func_00216E00(void* a, void* b);
extern "C" void func_00216F00(void* a);
extern "C" void func_00217140(void* a);
extern "C" void func_00217220(void* a);
extern "C" void func_00423EE0(void* t);
extern "C" char D_007F86F0[];
struct T { char pad[0x18]; char* o; };
static inline void* setp(void** slot, void* n) {
    if (*slot != n) {
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(*slot, 1);
        *slot = n;
    }
    return *slot;
}
extern "C" void func_00423070(T* t) {
    char* o = t->o;
    char* s2 = o + 0x58;
    void** s0 = (void**)(o + 0x68);
    LoadNcpFilesFromArchive(s2, o + 0x2C);
    void* n = new CC_00216C70();
    void* r = setp(s0, n);
    if (r) {
        func_00216E00(r, func_00222FE0(s2, D_007F86F0));
        func_00216F00(*s0);
        func_00217140(*s0);
        func_00217220(*s0);
        func_00423EE0(t);
    }
}
