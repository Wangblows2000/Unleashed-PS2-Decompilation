/* w17: ENM_NIGH 0x0093C030, 260 bytes. Initialiser: run a helper with a global id, apply a vector copy of the member at +0x4D0 through a helper, look up two nodes, hand them to helpers and virtual methods, set two members to the address of the block at +0x5A0, call two more virtual methods, copy a float; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17Self {
    u8 pad[0x1C];
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(s32 a, s32 b); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35(); virtual void f36(); virtual void f37(void* a); virtual void f38();
};
extern "C" s32 D_00872A34;
extern "C" void func_0093F540(W17Self* o, s32 a, s32 b);
extern "C" CVector_ENM_NIGH func_001F9D00(void* p);
extern "C" void func_00278330(W17Self* o, W17Self* o2, const CVector_ENM_NIGH& v, void* p, f32 a, f32 b);
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" void func_0093F3D0(W17Self* o, void* n);
extern "C" void func_0093F6A0(W17Self* o, void* n);
extern "C" void func_0093C030(W17Self* self) {
    u8* s = (u8*)self;
    func_0093F540(self, 0xA, D_00872A34);
    func_00278330(self, self, func_001F9D00(s + 0x4D0), s + 0x530, *(f32*)(s + 0x9D4), *(f32*)(s + 0xCA4));
    void* n = func_001F7C90(1, 0xA);
    func_0093F3D0(self, n);
    self->f37(func_001F7C90(1, 8));
    *(u8**)(s + 0x594) = s + 0x5A0;
    *(u8**)(s + 0x598) = s + 0x5A0;
    func_0093F6A0(self, n);
    self->f19(2, 0x10003E8);
    self->f38();
    f32 v = (*(s32*)(s + 0xA00) == 0) ? *(f32*)(s + 0xCB0) : 0.0f;
    *(f32*)(s + 0xADC) = v;
}
