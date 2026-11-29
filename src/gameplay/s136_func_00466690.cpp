#include "common.h"
class UnkVirt_00466690 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
extern "C" int func_001F7D20(int);
extern "C" void* func_001FE860(void*, int, int, int);
extern "C" int func_001FE6E0(void*);
extern "C" int func_001FEE70(void*, int);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_00108D70(void*, int, int);
extern "C" UnkVirt_00466690* func_001090D0(void*, int);
extern "C" void func_00215630(void*, int);
extern "C" void func_002152F0(void*, void*);
struct Ent { short a; char pad[0x16]; };
extern Ent D_007FC740[];
extern "C" void func_00466690(char* t) {
    void* s3 = (void*)func_001F7D20(D_007FC740[*(int*)(t + 0x1A0)].a);
    char b1[0x10], b2[0x10];
    void* s1 = func_001FE860(b1, 0xB, 8, 0x12);
    int s2 = func_001FEE70(s1, func_001FE6E0(b2));
    int v = *(int*)(func_000FDA10(func_000FDA10(s3, 3), 0) + 0x18);
    func_00108D70(t, *(int*)(func_000FDA10(func_000FDA10(s3, 3), 0) + 0x14), v);
    func_00215630(func_001090D0(t, 0), 0);
    func_001090D0(t, 0)->v3(s2);
    func_002152F0(func_001090D0(t, 0), t + 0xC0);
}
