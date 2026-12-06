// near miss: 11/42, s8 sign-extend of $zero emitted as daddu v0 then dsll32; shifted
#include "common.h"
struct Arg_004A47A0 {
    s32 v;
};
struct Small_004A47A0 { s8 v; };
extern "C" u8 D_0085B710[];
extern "C" u8 D_0087C320[];
extern "C" void* D_0087389C;
extern "C" void func_000D85D0(void* self);
extern "C" void func_000E57E0(void* p);
extern "C" Arg_004A47A0* func_000E57D0(Arg_004A47A0* t, s32 v);
extern "C" void func_000E57C0(void* dst, Arg_004A47A0* src);
extern "C" void func_000D91A0(void* self, s32 n);
extern "C" s32 func_000E6890(void* p);
extern "C" void func_000E6880(void* p, s32 v);
extern "C" u8* MCredit_Construct(u8* self) {
    func_000D85D0(self);
    *(void**)self = D_0085B710;
    *(s32*)(self + 0x4) = 0;
    *(s32*)(self + 0x8) = 0;
    func_000E57E0(self + 0x14);
    if (D_0087389C == 0) {
        D_0087389C = self;
    }
    *(s32*)(self + 0x10) = 0;
    *(s32*)(self + 0xC) = Small_004A47A0().v;
    Arg_004A47A0 t;
    func_000E57C0(self + 0x14, func_000E57D0(&t, 0));
    *(s32*)(self + 0x1C) = 0;
    func_000D91A0(self, 0x3C);
    func_000E6880(D_0087C320, func_000E6890(D_0087C320));
    return self;
}
/* MCredit_Construct was func_004A47A0 (address 0x004A47A0); evidence: analysis/naming/names.csv */
