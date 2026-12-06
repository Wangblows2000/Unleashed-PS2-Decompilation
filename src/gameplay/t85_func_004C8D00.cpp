#include "common.h"
// Spawns missing children (TENTATIVE): for each empty slot i of the array at +0x1B0 (count +0x19C),
// computes a position along the axis of the transform at +0xC0 (spacing +0x1A0), notifies
// func_004C96F0 and creates a 0x1B0-byte child (base ctor GimRing_Construct2, vptrs D_0085C210/D_0085C240).
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" C_0084A2C0 func_001F9D00(void* m);
extern "C" C_0084A2C0 func_001F9C80(void* m);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 s);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_004C96F0(char* self, const C_0084A2C0& p);
extern "C" u8 D_0085C210[];
extern "C" u8 D_0085C240[];
extern "C" void GimRing_Construct2(void* t, const C_0084A2C0& p, s32 z);
extern "C" void func_004C8D00(char* self) {
    for (s32 i = 0; i < *(u32*)(self + 0x19C); i++) {
        void** slot = (void**)((int)self + (i << 2) + 0x1B0);
        if (*slot) continue;
        C_0084A2C0 p = func_000ED300(func_001F9D00(self + 0xC0),
                                     func_0016F6D0(func_001F93C0(func_001F9C80(self + 0xC0)),
                                                   (f32)i * *(f32*)(self + 0x1A0)));
        func_004C96F0(self, p);
        char* c;
        if ((c = (char*)func_000D6BD0(0x1B0)) != 0) {
            GimRing_Construct2(c, p, 0);
            *(u8**)(c + 0x1C) = D_0085C210;
            *(u8**)(c + 0x48) = D_0085C240;
        }
        *slot = c;
    }
}
