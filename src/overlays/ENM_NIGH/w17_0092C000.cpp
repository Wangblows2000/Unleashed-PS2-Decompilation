/* w17: ENM_NIGH 0x0092C000, 208 bytes. When the counter at +0x1060 is below 2, run a discarded vector helper, copy two members from the argument, copy the matrix at +0xAB0, apply it through two conversion helpers, clear a flag and call a state helper; returns 1; roles TENTATIVE. */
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
extern "C" u8 D_0097BB80[];
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" CVector_ENM_NIGH func_001F9D00(W17M* m);
extern "C" W17Q func_001F8B90(W17M* m);
extern "C" void func_00278B40(u8* o, const CVector_ENM_NIGH& q);
extern "C" void func_00278BB0(u8* o, const W17Q& v);
extern "C" void func_0092AC70(u8* o, void* p);
extern "C" s32 func_0092C000(u8* self, u8* arg) {
    if (*(s32*)(self + 0x1060) < 2) {
        func_008D0250(self + 0xCD0, *(void**)(arg + 0x10));
        *(s32*)(self + 0xD24) = *(s32*)(arg + 0x14);
        *(s32*)(self + 0xD88) = *(u8*)(arg + 0x18);
        W17M m = *(W17M*)(self + 0xAB0);
        func_00278B40(self, func_001F9D00(&m));
        func_00278BB0(self, func_001F8B90(&m));
        if (*(s32*)(self + 0xD84) != 0) *(s32*)(self + 0xD84) = 0;
        func_0092AC70(self, D_0097BB80);
    }
    return 1;
}
