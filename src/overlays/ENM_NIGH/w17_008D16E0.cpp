/* w17: ENM_NIGH 0x008D16E0, 168 bytes. Look up a transform by a key chosen from a flag; when found, convert it, multiply it with the member matrix at +0xD90, and apply the product through two helpers; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
    W17M& operator=(const W17M& o) { func_001FA490(this, &o); return *this; }
};
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17Q { f32 a, b, c, d; };
extern "C" u8 D_00972C80[];
extern "C" u8 D_00972C90[];
extern "C" s32 func_0039CCF0(void* h, void* key, W17M* out, s32 z);
extern "C" void func_001F9E60(W17M* m);
extern "C" W17M func_001FA500(void* a, W17M* b);
extern "C" CVector_ENM_NIGH func_001F9D00(W17M* m);
extern "C" W17Q func_001F8B90(W17M* m);
extern "C" void func_00278B40(u8* o, const CVector_ENM_NIGH& q);
extern "C" void func_00278BB0(u8* o, const W17Q& v);
extern "C" void func_008D16E0(u8* self) {
    void* key = (*(s32*)(self + 0xDD0) == 0) ? (void*)D_00972C80 : (void*)D_00972C90;
    W17M q;
    if (func_0039CCF0(*(void**)(self + 0x594), key, &q, 0)) {
        func_001F9E60(&q);
        W17M t = func_001FA500(self + 0xD90, &q);
        func_00278B40(self, func_001F9D00(&t));
        func_00278BB0(self, func_001F8B90(&t));
    }
}
