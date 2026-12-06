#include "common.h"
extern "C" {
void* func_00119AD0(void* a);
void sq_settop(void* a, void* b);
void SquirrelObject_Construct(void* o);
void SquirrelObject_Destruct(void* o, int f);
void SquirrelObject_CopyConstruct(void* d, void* s);
s32 SqPlus_CreateClass(void* a, void* o, void* fn, s32 c, s32 d);
void CreateFunction_InObject(void* o, void* s, void* fn, void* d, s32 z);
void SqClass_InitObjectTableAndHierarchy(void* o);
void func_00436990(void);
void func_00436700(void);
extern u8 D_007FA408[];
s32 clNPCTalk_RegisterClassType(void* a0, void* a1, s32 a2, s32 a3) {
    void* s0 = func_00119AD0(a1);
    char l40[16];
    char l30[16];
    char l20[16];
    SquirrelObject_Construct(l40);
    if (SqPlus_CreateClass(a1, l40, (void*)func_00436990, a2, a3)) {
        CreateFunction_InObject(l30, l40, (void*)func_00436700, D_007FA408, 0);
        SquirrelObject_Destruct(l30, -1);
        SquirrelObject_CopyConstruct(l20, l40);
        SqClass_InitObjectTableAndHierarchy(l20);
        SquirrelObject_Destruct(l20, -1);
    }
    sq_settop(a1, s0);
    SquirrelObject_CopyConstruct(a0, l40);
    SquirrelObject_Destruct(l40, -1);
    return 0;
}
}
/* clNPCTalk_RegisterClassType was func_00439220 (address 0x00439220); evidence: analysis/naming/names.csv */
