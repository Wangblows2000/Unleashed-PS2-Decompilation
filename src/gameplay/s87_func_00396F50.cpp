#include "common.h"
class UnkVirt_00396F50 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); };
struct T { char b[16]; };
extern "C" void* func_00398E40();
extern "C" int func_00399120(void* a);
extern "C" int func_00399130(void* a);
extern "C" void func_001096B0(void* a, int b);
extern "C" void AddShapeCollision(void* a, int b);
extern "C" UnkVirt_00396F50* func_00109970(void* a, int n);
extern "C" UnkVirt_00396F50* func_00109540(void* a, int n);
extern "C" T* func_001FE690(T* o);
extern "C" T* Bitset128_ConstructWithBit(T* o, int n);
extern "C" T* func_001FE9D0(T* o, int n, int m);
extern "C" void* func_001FEE70(T* a, T* b);
extern "C" void func_00396F50(void* self) {
    T t70, t60, t50, t40;
    func_001096B0(self, func_00399120(func_00398E40()));
    UnkVirt_00396F50* s1 = func_00109970(self, 0);
    T* p = func_001FE690(&t70);
    s1->v3(func_001FEE70(p, Bitset128_ConstructWithBit(&t60, 0xB)));
    AddShapeCollision(self, func_00399130(func_00398E40()));
    s1 = func_00109540(self, 0);
    p = func_001FE690(&t50);
    s1->v3(func_001FEE70(p, func_001FE9D0(&t40, 0xB, 0x13)));
}
