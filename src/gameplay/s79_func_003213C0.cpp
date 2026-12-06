#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" void SquirrelObject_Construct(void*);
extern "C" int SqPlus_CreateClass(void*, void*, void*, int, int);
extern "C" void SquirrelObject_CopyConstruct(void*, void*);
extern "C" void SqClass_InitObjectTableAndHierarchy(void*);
extern "C" void SquirrelObject_Destruct(void*, int);
extern "C" void sq_settop(void*, int);
extern "C" char D_00320B90[];
extern "C" int func_003213C0(void* out, void* h, int a, int b) {
    char t[0x10];
    char u[0x10];
    int s = func_00119AD0(h);
    SquirrelObject_Construct(t);
    if (SqPlus_CreateClass(h, t, D_00320B90, a, b)) {
        SquirrelObject_CopyConstruct(u, t);
        SqClass_InitObjectTableAndHierarchy(u);
        SquirrelObject_Destruct(u, -1);
    }
    sq_settop(h, s);
    SquirrelObject_CopyConstruct(out, t);
    SquirrelObject_Destruct(t, -1);
    return 0;
}
