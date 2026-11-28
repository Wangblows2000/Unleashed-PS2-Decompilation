/*
 * func_000E1830 -- SLUS_218.46, 0x000E1830, 88 bytes. Names are placeholders.
 * If func_000E1FB0(self) == 0 returns self+0xC04. Else returns e[idx].v5() with e = elements of 0x300 bytes at self.
 * TENTATIVE: parameter and return types; class layout; meaning of slot 5.
 */
#include "common.h"
class B { public: char pad[0x110]; virtual s32 v0(); virtual s32 v1(); virtual s32 v2(); virtual s32 v3(); virtual s32 v4(); virtual s32 v5(); };
class E : public B { public: char pad2[0x300-0x114]; };
extern "C" s32 func_000E1FB0(void* self);
extern "C" s32 func_000E1830(void* self, s32 idx) {
    s32 r = func_000E1FB0(self);
    if (r != 0) {
        E* e = (E*)self;
        return e[idx].v5();
    }
    return (s32)((u8*)self + 0xC04);
}
