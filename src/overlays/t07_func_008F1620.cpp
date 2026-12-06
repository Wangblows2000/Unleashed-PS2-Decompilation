#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 v[4]; V4(const V4& o); };
struct CC_CVector_50 { char pad[0x90]; CC_CVector_50(); };
struct Pair { s32 k; void* v; Pair(s32 a, void* b) : k(a), v(b) {} };
struct InsRes { void* it; s32 ok; };
extern void* D_00872F58;
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" V4 func_001F1180(void* p);
extern "C" f32 func_001F12C0(f32 v);
extern "C" void* hkpCapsuleShape_Construct(H* p, V4* a, V4* b, f32 r);
extern "C" void func_002F7090(CC_CVector_50* o, s32 k, void* s, void* d);
extern "C" void func_002F7280(CC_CVector_50* o, void* w, s32 k);
extern "C" InsRes func_008F3C90(void* m, const Pair& p);
inline H* MakeShape(void* a, void* b, f32 r) {
    V4 va = func_001F1180(a);
    V4 vb = func_001F1180(b);
    f32 rr = func_001F12C0(r);
    H* q = func_00552A30(D_00872F58, 0x40, 0x26);
    q->sz = 0x40;
    if (q) q = (H*)hkpCapsuleShape_Construct(q, &va, &vb, rr);
    return q;
}
extern "C" void func_008F1620(char* self, void* d, s32 k, void* a, void* b, f32 r) {
    CC_CVector_50* o = new CC_CVector_50();
    func_002F7090(o, k, MakeShape(a, b, r), d);
    func_002F7280(o, *(void**)(self + 0x594), k);
    func_008F3C90(self + 0xBC0, Pair(k, o));
}
