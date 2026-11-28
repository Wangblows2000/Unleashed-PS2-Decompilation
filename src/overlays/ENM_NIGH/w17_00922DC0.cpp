/* w17: ENM_NIGH 0x00922DC0, 144 bytes. Look up a transform by a key chosen from a flag; when found, convert it, multiply it with the member matrix at +0xAB0 and return that product by value; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
    W17M& operator=(const W17M& o) { func_001FA490(this, &o); return *this; }
};
extern "C" u8 D_0097AB80[];
extern "C" u8 D_0097AB90[];
extern "C" s32 func_0039CCF0(void* h, void* key, W17M* out, s32 z);
extern "C" void func_001F9E60(W17M* m);
extern "C" W17M func_001FA500(void* a, W17M* b);
extern "C" W17M func_00922DC0(u8* o) {
    W17M a;
    W17M b;
    void* key = (*(s32*)(o + 0xAF0) == 0) ? (void*)D_0097AB80 : (void*)D_0097AB90;
    if (func_0039CCF0(*(void**)(o + 0x594), key, &a, 0)) {
        func_001F9E60(&a);
        b = func_001FA500(o + 0xAB0, &a);
    }
    return b;
}
