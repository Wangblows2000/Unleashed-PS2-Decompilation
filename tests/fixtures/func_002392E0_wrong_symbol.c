/* Negative control: deliberately wrong symbol address (0x00850DB0 instead of 0x00850DA8). Must MISMATCH. */
#include "common.h"

extern void* D_00850DB0[];

typedef struct Unk2392E0 {
    void** unk0; /* 0x00850DA8 */
    s32 unk4;
} Unk2392E0;

Unk2392E0* func_002392E0(Unk2392E0* self, s32 arg1) {
    self->unk0 = D_00850DB0;
    self->unk4 = arg1;
    return self;
}
