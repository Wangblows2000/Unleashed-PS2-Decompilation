#include "common.h"
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
extern "C" s32 D_00872F58;
extern "C" void* func_00552A30(s32 pool, u32 n, s32 tag);
class CC_hkpCapsuleShape {
public:
    char pad[0x40];
    CC_hkpCapsuleShape(const V4& a, const V4& b, f32 f);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((char*)p + 4) = n;
        return p;
    }
};
struct S { char pad[0x20]; CC_hkpCapsuleShape* p20; CC_hkpCapsuleShape* p24; };
extern "C" void func_00398F70(S* s) {
    s->p20 = new CC_hkpCapsuleShape(V4(0.0f, 0.2f, 0.0f, 0.0f), V4(0.0f, 1.0f, 0.0f, 0.0f), 0.5f);
    s->p24 = new CC_hkpCapsuleShape(V4(0.0f, 0.2f, 0.0f, 0.0f), V4(0.0f, 1.2f, 0.0f, 0.0f), 0.7f);
}
