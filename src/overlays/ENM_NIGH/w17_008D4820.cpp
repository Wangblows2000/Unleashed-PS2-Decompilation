/* w17: ENM_NIGH 0x008D4820, 168 bytes. Copy a matrix obtained through a virtual call, then for each element of the array at +0xA80 (stride 0x80, count at +0xA84) build a transformed matrix with a helper and pass it to the element's virtual method; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
    W17M& operator=(const W17M& o) { func_001FA490(this, &o); return *this; }
};
struct W17Elem {
    u8 pad[0x60];
    virtual void f0();
    virtual void f1(s32 a, W17M* m, void* s);
};
struct W17Self {
    u8 pad[0x1C];
    virtual W17M* f0(); virtual W17M* f1(); virtual W17M* f2(); virtual W17M* f3(); virtual W17M* f4(); virtual W17M* f5(); virtual W17M* f6(); virtual W17M* f7(); virtual W17M* f8(); virtual W17M* f9(); virtual W17M* f10(); virtual W17M* f11(); virtual W17M* f12(); virtual W17M* f13(); virtual W17M* f14(); virtual W17M* f15(); virtual W17M* f16(); virtual W17M* f17(); virtual W17M* f18(); virtual W17M* f19(); virtual W17M* f20(); virtual W17M* f21(); virtual W17M* f22(); virtual W17M* f23(); virtual W17M* f24();
};
extern "C" W17M func_0031D5F0(void* e, void* h, W17M* m);
extern "C" void func_008D4820(u8* self) {
    W17M mc;
    W17M ma = *((W17Self*)self)->f24();
    for (s32 i = 0; i < *(s32*)(self + 0xA84); i++) {
        W17M mb = func_0031D5F0(*(u8**)(self + 0xA80) + i * 128, *(void**)(self + 0x594), &ma);
        mc = mb;
        ((W17Elem*)(*(u8**)(self + 0xA80) + i * 128))->f1(1, &mc, self);
    }
}
