#include "common.h"
struct W { u32 d[4]; };
struct S { u32 d[8]; };
extern S* D_00872C08;
extern s8 D_00872C04;
extern S D_00874500;
extern W D_00891EA0;
extern "C" s32 func_003207A0(void*);
extern "C" void func_000D0230(S*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(S* m, void (*d)(), W* b);
extern "C" void func_000D0320(S*, s32, s32);
extern "C" s32 func_003FAE30(void*);
extern "C" s32 MMovie_vfunc01(u8* self) {
    if (func_003207A0(self)) {
        if (!D_00872C08) {
            if (!D_00872C04) {
                func_000D0230(&D_00874500);
                func_00539F80(&D_00874500, func_000D02D0, &D_00891EA0);
                D_00872C04 = 1;
            }
            D_00872C08 = &D_00874500;
        }
        S* p = D_00872C08;
        s32 r = func_003207A0(self);
        func_000D0320(p, 0x1F, r);
        return 2;
    }
    return func_003FAE30(*(void**)(self + 0xC));
}
/* MMovie_vfunc01 was func_003FB9D0 (address 0x003FB9D0); evidence: analysis/naming/names.csv */
