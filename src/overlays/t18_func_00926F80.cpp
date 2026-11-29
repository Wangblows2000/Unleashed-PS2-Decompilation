#include "common.h"
extern "C" void func_000D6C10(void* p);
struct E926F80 { void* p; s32 x; };
struct O926F80 {
    u8 pad0[0xC];
    E926F80* unkC;
    s32 unk10;
    u8 pad14[0x64 - 0x14];
    void* unk64;
    s32 unk68;
    s32 unk6C;
};
static inline void Free(void*& p) {
    if (p) {
        func_000D6C10(p);
        p = 0;
    }
}
extern "C" void func_00926F80(O926F80* self) {
    if (self->unk64) {
        Free(self->unk64);
        self->unk68 = 0;
        self->unk6C = 0;
    }
    E926F80* e = self->unkC;
    if (e) {
        for (s32 i = 0; i < self->unk10; i++, e++) {
            if (e->p) {
                Free(e->p);
            }
        }
        Free(*(void**)&self->unkC);
        self->unk10 = 0;
    }
}
