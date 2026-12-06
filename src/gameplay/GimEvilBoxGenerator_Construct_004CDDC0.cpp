#include "common.h"
extern "C" s32 D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_000E5540(s32, s32);
extern "C" void Gimmick_Construct2(void*, s32*, s32);
extern "C" void func_004CE080(void*);
extern "C" void func_004CDF80(void*);
extern "C" u8 D_00877120[];
extern "C" u8 D_000E4CE0[];
extern "C" u8 D_008986C0[];
extern "C" u8 D_0085C660[];
extern "C" u8 D_0085C690[];
extern "C" u8* GimEvilBoxGenerator_Construct(u8* self, s32* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, D_000E4CE0, D_008986C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (s32)D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 5));
    *(void**)(self + 0x1C) = D_0085C660;
    *(void**)(self + 0x48) = D_0085C690;
    s32* d = (s32*)(self + 0x170);
    s32 n = 13;
    do { *d = *src; n--; src++; d++; } while (n > 0);
    *(s32*)(self + 0x1A4) = 0;
    *(s32*)(self + 0x1A8) = 0;
    func_004CE080(d);
    func_004CDF80(self);
    return self;
}
/* GimEvilBoxGenerator_Construct was func_004CDDC0 (address 0x004CDDC0); evidence: analysis/naming/names.csv */
