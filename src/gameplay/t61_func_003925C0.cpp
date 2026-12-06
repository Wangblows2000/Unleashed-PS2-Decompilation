#include "common.h"
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void* heap, u32 n, s32 tag);
struct V { f32 x, y, z; s32 w; V(f32 a, f32 b) : x(a), y(b), z(5.0f), w(0) {} };
class CC_hkpBoxShape {
public:
    char pad[0x30];
    CC_hkpBoxShape(const V& v, f32 r);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((char*)p + 4) = n;
        return p;
    }
};
extern "C" void func_00392920(void* s);
struct S { char pad[0x19C]; f32 w; f32 h; char pad2[0x1B4 - 0x1A4]; CC_hkpBoxShape* p1B4; };
extern "C" void func_003925C0(S* s) {
    f32 w = 0.5f * s->w;
    f32 h = 0.5f * s->h;
    s->p1B4 = new CC_hkpBoxShape(V(w, h), 0.05f);
    func_00392920(s);
}
