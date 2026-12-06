#include "common.h"
extern "C" void TMainTask_Construct(void* a);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void* a, void (*b)(), void* c);
extern "C" void* func_000E5540(void* a, int n);
extern "C" void Gimmick_Construct2(void* a, void* b, void* c);
extern "C" void func_003925C0(void* a);
extern "C" void* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00890DF8[];
extern "C" u8 D_00855DC0[];
extern "C" u8 D_00855DF0[];
extern "C" char* GimRestartObject_Construct(char* self, int* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00890DF8);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_00855DC0;
    *(void**)(self + 0x48) = D_00855DF0;
    int* d = (int*)(self + 0x170);
    int n = 17;
    do { *d = *src; n--; src++; d++; } while (n > 0);
    *(int*)(self + 0x1B4) = 0;
    *(int*)(self + 0x1B8) = 0;
    func_003925C0(self);
    return self;
}
/* GimRestartObject_Construct was func_00392110 (address 0x00392110); evidence: analysis/naming/names.csv */
