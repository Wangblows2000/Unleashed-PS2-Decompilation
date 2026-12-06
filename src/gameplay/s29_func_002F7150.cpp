#include "common.h"
extern "C" void BasicString_AssignCStr(void*);
extern "C" void* func_000D6BD0(unsigned);
extern "C" void* CShapeCollision_Construct(void*, int, int);
extern "C" void func_001ECFB0(void*, void*);
extern void* D_00872F48;
extern "C" void func_002F7150(char* p, int a1, int a2, int a3) {
    BasicString_AssignCStr(p + 0x30);
    *(int*)(p + 0x28) = a2;
    void* o = func_000D6BD0(0x44);
    void* r = o;
    if (o) r = CShapeCollision_Construct(o, *(int*)(p + 0x28), a3);
    *(void**)(p + 0x2C) = r;
    func_001ECFB0(D_00872F48, r);
}
