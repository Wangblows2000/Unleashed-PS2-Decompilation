#include "common.h"
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" void CVector_Construct2(void*);
extern "C" void CVector_Destruct(void*);
extern "C" void* func_001FE690(void*);
extern "C" void* func_001FE9D0(void*, int, int);
extern "C" void* func_001FEE70(void*, void*);
extern u8 D_00852BB0[];
extern "C" char* CPyramidBase_Construct(char* self) {
    *(void**)(self + 0x128) = D_00852BB0;
    __construct_array(self, (void*)CVector_Construct2, (void*)CVector_Destruct, 0x10, 8);
    *(int*)(self + 0x110) = 0;
    *(int*)(self + 0x114) = 0;
    *(int*)(self + 0x118) = 0;
    *(int*)(self + 0x11C) = 0;
    *(int*)(self + 0x120) = 0;
    char b1[16];
    char b2[16];
    void* s = func_001FE690(b1);
    void* w = func_001FE9D0(b2, 0xB, 8);
    *(void**)(self + 0x124) = func_001FEE70(s, w);
    return self;
}
/* CPyramidBase_Construct was func_002BD0A0 (address 0x002BD0A0); evidence: analysis/naming/names.csv */
