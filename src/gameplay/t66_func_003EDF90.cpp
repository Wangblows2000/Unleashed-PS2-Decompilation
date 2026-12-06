#include "common.h"
extern "C" void* D_00872F58;
extern "C" void* D_00872FAC;
extern "C" void* D_00872F48;
extern "C" char D_007C2DE0[];
extern "C" void* func_00552A30(void*, int, int);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* func_001FE690(void* t);
extern "C" void* Bitset128_ConstructWithBit(void* t, s32 n);
extern "C" void* func_001FEF90(void* d, void* a, void* b);
extern "C" void func_001FE260(void* p, void* s);
extern "C" void func_001ECFB0(void* d, void* p);
inline void* operator new(unsigned int, void* a, int sz, int tag) {
    char* p = (char*)func_00552A30(a, sz, tag);
    *(u16*)(p + 4) = (u16)sz;
    return p;
}
class CC_hkpSphereShape { public: char pad[0x20]; CC_hkpSphereShape(f32); };
class CC_CShapeCollision {
public:
    char pad[0x44];
    CC_CShapeCollision(void* a, void* b);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct T3EDF90 { char b[0x10]; };
struct O3EDF90 { CC_hkpSphereShape* f0; CC_CShapeCollision* f4; };
extern "C" void func_003EDF90(O3EDF90* self) {
    T3EDF90 t40;
    T3EDF90 t30;
    void* a = func_001FE690(&t40);
    void* r = func_001FEF90(D_00872FAC, a, Bitset128_ConstructWithBit(&t30, 8));
    self->f0 = new (D_00872F58, 0x20, 0x26) CC_hkpSphereShape(0.29999998f);
    CC_CShapeCollision* q = new CC_CShapeCollision(self->f0, r);
    self->f4 = q;
    func_001FE260(q, D_007C2DE0);
    func_001ECFB0(D_00872F48, self->f4);
}
