#include "common.h"
struct S { void* vp; char p[0x1C - 4]; void* p1c; };
extern "C" void func_000E4880(void* a);
extern "C" void func_000D91A0(void* a, s32 b);
extern "C" s32 func_000E6890(void* a);
extern "C" void func_000E6880(void* a, s32 b);
extern "C" void func_000D85F0(void* a, s32 b);
extern "C" void func_000D6BF0(void* a);
extern "C" u8 D_0085B710[];
extern "C" u8 D_0087C320[];
extern S* D_0087389C;
extern "C" S* MCredit_Destruct(S* self, s16 flag) {
    if (self) {
        self->vp = D_0085B710;
        void* p = self->p1c;
        if (p) func_000E4880(p);
        self->p1c = 0;
        if (D_0087389C == self) D_0087389C = 0;
        func_000D91A0(self, 0x3C);
        func_000E6880(D_0087C320, func_000E6890(D_0087C320));
        func_000D85F0(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* MCredit_Destruct was func_004A4850 (address 0x004A4850); evidence: analysis/naming/names.csv */
