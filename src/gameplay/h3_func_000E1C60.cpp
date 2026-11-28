/*
 * func_000E1C60 -- SLUS_218.46, 0x000E1C60, 88 bytes. Names are placeholders.
 * If func_000E1FB0(self) == 0 returns 0. Else returns e[idx].v7() with e = elements of 0x300 bytes at self.
 * TENTATIVE: parameter and return types; class layout; meaning of slot 7.
 */
#include "common.h"
class B { public: char pad[0x110]; virtual s32 v0(); virtual s32 v1(); virtual s32 v2(); virtual s32 v3(); virtual s32 v4(); virtual s32 v5(); virtual s32 v6(); virtual s32 v7(); };
class E : public B { public: char pad2[0x300-0x114]; };
extern "C" s32 func_000E1FB0(void* self);
extern "C" s32 func_000E1C60(void* self, s32 idx) {
    s32 r = func_000E1FB0(self);
    if (r != 0) {
        E* e = (E*)self;
        return e[idx].v7();
    }
    return 0;
}
