#include "common.h"
extern "C" {
extern u8 D_0084A820[]; extern u8 D_0084A940[]; extern u8 D_0084A970[]; extern u8 D_0084A98C[];
void TObject_Construct(char*); void CMessageActor_Construct(char*); void CStateMachineBase_Construct(char*);
void func_000FAA90(char*, int*, int*); void func_000FAF60(char*, int*, int*);
void func_000F9BA0(char*); void func_000DF2A0(char*); void TObjCamera_Initialize(char*); void func_000E5580(char*, int);
void __construct_array(void*, void (*)(), void (*)(), int, int); void func_000E5EE0(); void func_000E5E20();
char* TObjCamera_Construct(char* p, int a1, int a2) {
    int t1, t2, t3, t4;
    TObject_Construct(p);
    CMessageActor_Construct(p + 0x20);
    char* q = p + 0x4C;
    CStateMachineBase_Construct(q);
    *(void**)q = D_0084A820;
    *(void**)(p + 0x1C) = D_0084A940;
    *(void**)(p + 0x48) = D_0084A970;
    *(void**)(p + 0x4C) = D_0084A98C;
    p[0xAC] = 0;
    char* r = p + 0xE0;
    func_000FAA90(r, &t1, &t2);
    *(int*)(r + 0x14) = 0;
    *(int*)(r + 0x18) = 0;
    func_000FAF60(r + 0x1C, &t3, &t4);
    func_000F9BA0(r + 0x2C);
    func_000DF2A0(p + 0x120);
    __construct_array(p + 0x200, func_000E5EE0, func_000E5E20, 0x50, 4);
    TObjCamera_Initialize(p);
    *(int*)(p + 0xDC) = a2;
    *(int*)(p + 0xB0) &= -2;
    func_000E5580(p, 3);
    return p;
}
}
/* TObjCamera_Construct was func_000F55E0 (address 0x000F55E0); evidence: analysis/naming/names.csv */
