#include "common.h"
extern "C" char D_00877120[];
extern "C" char D_00898640[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_0085C1A0[];
extern "C" u8 D_0085C1D0[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, void*);
struct B64 { u32 d[16]; };
inline void* getS() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00898640);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* GimRingGenerator3_Construct(char* self, B64* src) {
    Gimmick_Construct2(self, src, func_000E5540(getS(), 5));
    *(void**)(self + 0x1C) = D_0085C1A0;
    *(void**)(self + 0x48) = D_0085C1D0;
    *(B64*)(self + 0x170) = *src;
    for (s32 i = 0; i < 16; i++) {
        *(s32*)(self + (i << 2) + 0x1B0) = 0;
    }
    return self;
}
/* GimRingGenerator3_Construct was func_004C8B20 (address 0x004C8B20); evidence: analysis/naming/names.csv */
