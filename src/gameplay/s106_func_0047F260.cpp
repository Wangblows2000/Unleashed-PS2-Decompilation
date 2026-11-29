#include "common.h"
extern "C" s16 D_007FE3D8[];
extern "C" void* func_001F7D20(int);
extern "C" void* func_000FDA10(void*, int);
struct O { char pad[0xC0]; char m[0x20]; char pad2[0x19C-0xE0]; int idx; };
extern "C" void func_00108D70(O*, int, int);
class V { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3b(int); };
extern "C" V* func_001090D0(O*, int);
extern "C" void func_002152F0(V*, void*);
extern "C" int D_00872FA0;
extern "C" void func_0047F260(O* self) {
    void* h = func_001F7D20(D_007FE3D8[self->idx]);
    void* t = func_000FDA10(func_000FDA10(h, 3), 0);
    int a = *(int*)((char*)t + 0x18);
    void* u = func_000FDA10(func_000FDA10(h, 3), 0);
    func_00108D70(self, *(int*)((char*)u + 0x14), a);
    func_001090D0(self, 0)->v3b(D_00872FA0);
    func_002152F0(func_001090D0(self, 0), self->m);
}
