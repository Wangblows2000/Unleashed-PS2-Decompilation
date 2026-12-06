/* w17: ENM_NIGH 0x009055B0, 196 bytes. When two owner members are set, run two helpers, build a matrix from the owner with a helper, replace it by the owner's virtual matrix in one mode, and pass it to a placement helper; then optionally run a callback with the member at +0xA2C and two final state helpers; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
    W17M& operator=(const W17M& o) { func_001FA490(this, &o); return *this; }
};
struct W17Self {
    u8 pad[0x1C];
    virtual W17M* f0(); virtual W17M* f1(); virtual W17M* f2(); virtual W17M* f3(); virtual W17M* f4(); virtual W17M* f5(); virtual W17M* f6(); virtual W17M* f7(); virtual W17M* f8(); virtual W17M* f9(); virtual W17M* f10(); virtual W17M* f11(); virtual W17M* f12(); virtual W17M* f13(); virtual W17M* f14(); virtual W17M* f15(); virtual W17M* f16(); virtual W17M* f17(); virtual W17M* f18(); virtual W17M* f19(); virtual W17M* f20(); virtual W17M* f21(); virtual W17M* f22(); virtual W17M* f23(); virtual W17M* f24();
};
extern "C" void func_000D9530(void* p);
extern "C" void func_00388EE0(void* p);
extern "C" s32 func_008E0260(W17M* m, W17Self* s);
extern "C" s32 func_0039CC40(void* h);
extern "C" void func_000D98A0(W17M* m, void* a, void* b, u32 c, s32 d, s32 e);
extern "C" void func_002F39F0(void* p);
extern "C" void func_00278A40(void* o);
extern "C" void func_002EEAA0();
extern "C" void EnmDarkFloatNormal_vfunc05_ENM_NIGH(W17Self* self) {
    u8* s = (u8*)self;
    if (*(s32*)(s + 0xBC0) != 0) {
        if (*(s32*)(s + 0xBC4) != 0) {
            func_000D9530(s + 0x4B0);
            func_00388EE0(s + 0xC6C);
            W17M m;
            func_008E0260(&m, self);
            if (func_0039CC40(*(void**)(s + 0x594)) == 1) m = *self->f24();
            func_000D98A0(&m, *(void**)(s + 0x598), *(void**)(s + 0x594), 0x80000000u, 0, 1);
            if (*(s32*)(s + 0xBC8) != 0) func_002F39F0(*(void**)(s + 0xA2C));
            func_00278A40(self);
            func_002EEAA0();
        }
    }
}
