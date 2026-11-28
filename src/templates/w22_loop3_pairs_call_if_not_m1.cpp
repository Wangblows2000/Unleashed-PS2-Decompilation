// Family template: if (D_@A0@->wN0 != 0) for (i = 0; i < 3; i++) if (this->pair[i].a != -1) func_@A1@(this, &this->pair[i], 2, 0); pairs of 8 bytes at +N1.
// SYMBOL: func_@SELF@
#include "common.h"
struct W22Pair_@SELF@ { s32 a; s32 b; };
struct W22S_@SELF@ { u8 unk0[@N1@]; W22Pair_@SELF@ pair[3]; };
struct W22G_@SELF@ { u8 unk0[@N0@]; u32 unkN; };
extern "C" W22G_@SELF@* D_@A0@;
extern "C" void func_@A1@(void* self, void* p, s32 a, s32 b);
extern "C" void func_@SELF@(W22S_@SELF@* self) {
    if (D_@A0@->unkN) {
        for (u32 i = 0; i < 3; i++) {
            if (self->pair[i].a != -1) func_@A1@(self, &self->pair[i], 2, 0);
        }
    }
}
