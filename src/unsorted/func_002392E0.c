/*
 * CPathDatabaseWrapper_Construct -- SLUS_218.46, 0x002392E0, 24 bytes.
 * Stores the address 0x00850DA8 at this+0 and the second argument at this+4, returns this.
 * Shape of a C++ constructor installing a vtable pointer (TENTATIVE: 0x00850DA8 not yet shown to be a vtable).
 * Names are placeholders; the original source file is unknown.
 */
#include "common.h"

extern void* D_00850DA8[];

typedef struct Unk2392E0 {
    void** unk0; /* 0x00850DA8 */
    s32 unk4;
} Unk2392E0;

Unk2392E0* CPathDatabaseWrapper_Construct(Unk2392E0* self, s32 arg1) {
    self->unk0 = D_00850DA8;
    self->unk4 = arg1;
    return self;
}
/* CPathDatabaseWrapper_Construct was func_002392E0 (address 0x002392E0); evidence: analysis/naming/names.csv */
