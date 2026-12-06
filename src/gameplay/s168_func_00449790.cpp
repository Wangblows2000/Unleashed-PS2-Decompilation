#include "common.h"
extern "C" void func_00108F90(void* s);
extern "C" void func_000D6C10(void* p);
extern "C" void func_00539630(void* p, void* d);
extern "C" void CVector_Destruct();
struct S { char pad[0x194]; void* f194; char* f198; };
inline void da(char* p) { if (p) func_000D6C10(p - 0x10); }
extern "C" void func_00449790(S* s) {
    func_00108F90(s);
    if (s->f198) {
        da(s->f198);
        s->f198 = 0;
    }
    if (s->f194) {
        func_00539630(s->f194, (void*)CVector_Destruct);
        s->f194 = 0;
    }
}
