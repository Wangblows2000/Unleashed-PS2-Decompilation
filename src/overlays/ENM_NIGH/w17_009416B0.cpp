/* w17: ENM_NIGH 0x009416B0, 172 bytes. Start from a copy of a global matrix, look up a transform by a key chosen from a flag; when found convert it, multiply with the member matrix at +0xBA0, adjust the product against the global copy and return it by value; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
    W17M& operator=(const W17M& o) { func_001FA490(this, &o); return *this; }
};
extern "C" W17M D_007C2DE0;
extern "C" u8 D_0097E8D0[];
extern "C" u8 D_0097E8E0[];
extern "C" s32 func_0039CCF0(void* h, void* key, W17M* out, s32 z);
extern "C" void func_001F9E60(W17M* m);
extern "C" void Matrix4_Multiply_InPlace(W17M* m, W17M* r);
extern "C" W17M func_001FA500(void* a, W17M* b);
extern "C" W17M func_009416B0(u8* o) {
    W17M a = D_007C2DE0;
    W17M q;
    W17M b;
    void* key = (*(s32*)(o + 0xBE0) == 0) ? (void*)D_0097E8D0 : (void*)D_0097E8E0;
    if (func_0039CCF0(*(void**)(o + 0x594), key, &q, 0)) {
        func_001F9E60(&q);
        b = func_001FA500(o + 0xBA0, &q);
        Matrix4_Multiply_InPlace(&b, &a);
    }
    return b;
}
