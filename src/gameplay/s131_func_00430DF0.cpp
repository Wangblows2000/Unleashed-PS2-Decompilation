#include "common.h"
class UnkVirt_00430DF0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
extern "C" int D_00872F94;
extern "C" UnkVirt_00430DF0* func_001090D0(void*, int);
extern "C" int func_001FE7A0(void*, int, int);
extern "C" int func_001FE6E0(void*);
extern "C" int func_001FEE70(int, int);
extern "C" void func_00430DF0(void* self, int f) {
    if (f) {
        char b70[16], b60[16], b50[16], b40[16];
        UnkVirt_00430DF0* o = func_001090D0(self, 0);
        int t = func_001FE7A0(b70, 0xB, 8);
        o->v3(func_001FEE70(t, func_001FE6E0(b60)));
        o = func_001090D0(self, 1);
        t = func_001FE7A0(b50, 0xB, 8);
        o->v3(func_001FEE70(t, func_001FE6E0(b40)));
    } else {
        func_001090D0(self, 0)->v3(D_00872F94);
        func_001090D0(self, 1)->v3(D_00872F94);
    }
}
