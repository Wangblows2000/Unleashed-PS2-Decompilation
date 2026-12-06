#include "common.h"
struct P8 { char b[8]; };
struct L { char b[16]; };
extern void* D_00872F70;
extern "C" {
void sq_pushobject(void*, P8);
void CreateFunction(L*, int, int, int);
void func_00119B60(void*, int);
void SquirrelObject_CopyConstruct(void*, L*);
void SquirrelObject_Destruct(L*, int);
}
extern "C" int CreateFunction_InObject(void* self, char* p, int a, int b, int c) {
    L l;
    sq_pushobject(D_00872F70, *(P8*)(p + 4));
    CreateFunction(&l, a, b, c);
    func_00119B60(D_00872F70, 1);
    SquirrelObject_CopyConstruct(self, &l);
    SquirrelObject_Destruct(&l, -1);
    return 0;
}
/* CreateFunction_InObject was func_001F5D40 (address 0x001F5D40); evidence: analysis/naming/names.csv */
