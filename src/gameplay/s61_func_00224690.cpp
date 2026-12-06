#include "common.h"
extern "C" int func_00119AD0(void* p);
extern "C" void sq_settop(void* p, int v);
extern "C" void SquirrelObject_Construct(void* d);
extern "C" int func_00223870(void);
extern "C" int SqPlus_CreateClass(void* p, void* s, int n, int a, int b);
extern "C" void CreateFunction_InObject(void* d, void* s, void* f, void* n, int z);
extern "C" void SquirrelObject_Destruct(void* d, int f);
extern "C" void SquirrelObject_CopyConstruct(void* d, void* s);
extern "C" void SqClass_InitObjectTableAndHierarchy(void* d);
extern "C" void func_00223630();
extern "C" u8 D_007C5CE0[];
extern "C" int func_00224690(void* out, void* p, int a, int b) {
    char s[16];
    int old = func_00119AD0(p);
    SquirrelObject_Construct(s);
    if (SqPlus_CreateClass(p, s, func_00223870(), a, b)) {
        char t[16];
        CreateFunction_InObject(t, s, (void*)func_00223630, D_007C5CE0, 0);
        SquirrelObject_Destruct(t, -1);
        char u[16];
        SquirrelObject_CopyConstruct(u, s);
        SqClass_InitObjectTableAndHierarchy(u);
        SquirrelObject_Destruct(u, -1);
    }
    sq_settop(p, old);
    SquirrelObject_CopyConstruct(out, s);
    SquirrelObject_Destruct(s, -1);
    return 0;
}
