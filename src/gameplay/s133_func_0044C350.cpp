#include "common.h"
struct E20 { short a; char pad[18]; };
extern "C" E20 D_007FB1E0[];
extern "C" int func_001F7D20(int a);
extern "C" void* func_001FE7A0(void* out, int a, int b);
extern "C" void* func_001FE6E0(void* out);
extern "C" int func_001FEE70(void* a, void* b);
extern "C" char* func_000FDA10(void* o, int i);
extern "C" void func_00108D70(void* t, int a, int b);
extern "C" void* func_001090D0(void* t, int i);
extern "C" void func_00215630(void* o, int v);
extern "C" void func_002152F0(void* o, void* v);
class UnkVirt_0044C350 { public: char pad[0]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
struct B16 { char b[16]; };
extern "C" void func_0044C350(char* self) {
    B16 o1;
    B16 o2;
    int s3 = func_001F7D20(D_007FB1E0[*(int*)(self + 0x1A0)].a);
    void* p1 = func_001FE7A0(&o1, 8, 0x12);
    int r = func_001FEE70(p1, func_001FE6E0(&o2));
    int a = *(int*)(func_000FDA10(func_000FDA10((void*)s3, 3), 0) + 0x18);
    int b = *(int*)(func_000FDA10(func_000FDA10((void*)s3, 3), 0) + 0x14);
    func_00108D70(self, b, a);
    func_00215630(func_001090D0(self, 0), 0);
    ((UnkVirt_0044C350*)func_001090D0(self, 0))->v3(r);
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
}
