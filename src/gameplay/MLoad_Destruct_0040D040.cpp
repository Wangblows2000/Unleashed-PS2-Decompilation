#include "common.h"
extern "C" u8 D_00857E30[], D_00857E80[];
extern "C" void* D_008735F0;
extern "C" void func_0040D0E0(void* p, int k);
extern "C" void CMessageActor_Destruct(void* p, int k);
extern "C" void MObjectSq_DeletingDestruct(void* p, int k);
extern "C" void func_000D6BF0(void* p);
extern "C" char* MLoad_Destruct(char* t, s16 f) {
    if (t) {
        *(void**)t = D_00857E30;
        *(void**)(t + 0x34) = D_00857E80;
        if (D_008735F0 == t) D_008735F0 = 0;
        func_0040D0E0(*(void**)(t + 0x50), 1);
        CMessageActor_Destruct(t + 0xC, 0);
        MObjectSq_DeletingDestruct(t, 0);
        if (f > 0) func_000D6BF0(t);
    }
    return t;
}
/* MLoad_Destruct was func_0040D040 (address 0x0040D040); evidence: analysis/naming/names.csv */
