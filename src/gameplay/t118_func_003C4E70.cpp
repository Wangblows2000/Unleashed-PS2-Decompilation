#include "common.h"
extern "C" void* func_00552A30(void* pool, unsigned int n, int tag);
extern void* D_00872F58;
class CC_001FA490 { public: char b[0x40]; CC_001FA490(const CC_001FA490&); };
struct V { f32 x, y, z; s32 w; V(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0) {} };
class CC_hkpBoxShape {
public:
    char pad[0x30];
    CC_hkpBoxShape(const V& v, f32 f);
    static void* operator new(unsigned int n) {
        void* m = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((char*)m + 4) = n;
        return m;
    }
};
class UnkVirt_003C4E70 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 n); };
extern "C" {
f32 func_003C60F0(void* p);
f32 func_003C60C0(void* p);
void func_001FA0D0(CC_001FA490* m, f32 a, f32 b, f32 c);
void func_00108E40(void* p, CC_hkpBoxShape* q, f32 a, f32 b, f32 c);
void AddShapeCollision(void* p, CC_hkpBoxShape* q);
UnkVirt_003C4E70* func_001090D0(void* p, int n);
UnkVirt_003C4E70* func_00109540(void* p, int n);
void func_002152F0(void* p, CC_001FA490* m);
void func_001FE260(void* p, CC_001FA490* m);
}

extern s32 D_00872F94;
extern "C" void func_003C4E70(char* self) {
    CC_001FA490 m(*(CC_001FA490*)(self + 0xC0));
    func_001FA0D0(&m, 0.0f, 0.5f * func_003C60F0(self), 0.0f);
    CC_hkpBoxShape* p = new CC_hkpBoxShape(V(0.5f * ((f32)*(u32*)(self + 0x1A0) * func_003C60C0(self)), 0.5f * func_003C60F0(self), 0.1f), 0.05f);
    *(CC_hkpBoxShape**)(self + 0x28C) = p;
    func_00108E40(self, p, 1.0f, 0.5f, 0.4f);
    func_001090D0(self, 0)->v3(D_00872F94);
    func_002152F0(func_001090D0(self, 0), &m);
    CC_hkpBoxShape* q = new CC_hkpBoxShape(V(0.5f * ((f32)*(u32*)(self + 0x1A0) * func_003C60C0(self)), 0.5f * func_003C60F0(self), 0.3f), 0.05f);
    *(CC_hkpBoxShape**)(self + 0x290) = q;
    AddShapeCollision(self, q);
    func_00109540(self, 0)->v3(D_00872F94);
    func_001FE260(func_00109540(self, 0), &m);
}
