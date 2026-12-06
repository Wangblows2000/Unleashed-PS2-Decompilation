#include "common.h"
extern "C" u8 D_0084B270[];
extern "C" void __dla__FPv_thunk_Forward(void*, s32);
extern "C" void func_000D6BF0(void*);
struct S { void* vp; char pad4[4]; volatile s32 n8; char padC[4]; void* p10; };
extern "C" S* SQBlob_Destruct(S* self, s16 flag) {
    if (self) {
        self->vp = D_0084B270;
        __dla__FPv_thunk_Forward(self->p10, self->n8);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* SQBlob_Destruct was func_00158320 (address 0x00158320); evidence: analysis/naming/names.csv */
