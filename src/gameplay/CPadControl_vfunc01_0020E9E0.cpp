#include "common.h"
struct S { char pad[0x2C0]; void* p; };
extern "C" void* Heap_Alloc(s32, s32, s32, s32);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_0020EB00(void*);
extern "C" void CAnalysisPad_vfunc01(void*, void*);
extern "C" void CPadControl_vfunc01(S* s, void* a) {
    if (s->p == 0) {
        s->p = Heap_Alloc(0x10, 0, 0, 0);
        func_0067ECC8(s->p, 0, 0x10);
        func_0020EB00(s);
    }
    CAnalysisPad_vfunc01(s, a);
}
/* CPadControl_vfunc01 was func_0020E9E0 (address 0x0020E9E0); evidence: analysis/naming/names.csv */
