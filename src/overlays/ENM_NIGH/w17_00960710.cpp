/* w17: ENM_NIGH 0x00960710, 252 bytes. Run a discarded vector helper, copy three members from the argument into the owner, look up a transform; when found convert it, multiply with the member matrix at +0xBC0, apply the product through two helpers; finally copy the matrix and call a state helper; returns 1; roles TENTATIVE. */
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
extern "C" u8 D_00980C70[];
extern "C" u8 D_00980C20[];
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" s32 func_0039CCF0(void* h, void* key, W17M* out, s32 z);
extern "C" void func_001F9E60(W17M* m);
extern "C" W17M func_001FA500(void* a, W17M* b);
extern "C" CVector_ENM_NIGH func_001F9D00(W17M* m);
extern "C" W17Q func_001F8B90(W17M* m);
extern "C" void func_00278B40(u8* o, const CVector_ENM_NIGH& q);
extern "C" void func_00278BB0(u8* o, const W17Q& v);
extern "C" void func_0095E930(u8* o, void* p);
extern "C" s32 func_00960710(u8* self, u8* arg) {
    W17M m;
    {
        CVector_ENM_NIGH t0 = func_008D0250(self + 0xA90, *(void**)(arg + 0x10));
    }
    *(s32*)(self + 0xB34) = *(s32*)(arg + 0x14);
    *(s32*)(self + 0xA44) = *(u8*)(arg + 0x18);
    *(s32*)(self + 0xA30) = 0;
    W17M q;
    W17M u;
    if (func_0039CCF0(*(void**)(self + 0x594), D_00980C70, &q, 0)) {
        func_001F9E60(&q);
        u = func_001FA500(self + 0xBC0, &q);
        func_00278B40(self, func_001F9D00(&u));
        func_00278BB0(self, func_001F8B90(&u));
    }
    m = u;
    func_0095E930(self, D_00980C20);
    return 1;
}
