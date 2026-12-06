#include "common.h"
class UnkVirt_003948C0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); };
struct T { char b[16]; };
extern "C" int D_00872F94;
extern "C" UnkVirt_003948C0* func_00109970(void* a, int n);
extern "C" UnkVirt_003948C0* func_00109540(void* a, int n);
extern "C" T* func_001FE690(T* o);
extern "C" T* Bitset128_ConstructWithBit(T* o, int n);
extern "C" void* func_001FEE70(T* a, T* b);
extern "C" void func_003948C0(void* self, int flag) {
    if (flag) {
        T t70, t60, t50, t40;
        UnkVirt_003948C0* s1 = func_00109970(self, 0);
        T* p = func_001FE690(&t70);
        s1->v3(func_001FEE70(p, Bitset128_ConstructWithBit(&t60, 0xB)));
        s1 = func_00109540(self, 0);
        p = func_001FE690(&t50);
        s1->v3(func_001FEE70(p, Bitset128_ConstructWithBit(&t40, 0x13)));
    } else {
        func_00109970(self, 0)->v3((void*)D_00872F94);
        func_00109540(self, 0)->v3((void*)D_00872F94);
    }
}
