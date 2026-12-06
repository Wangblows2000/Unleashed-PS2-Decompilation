#include "common.h"
extern "C" char D_00877120[];
extern "C" char D_008869E0[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void TMainTask_Construct(void* a);
extern "C" void TMainTask_Destruct(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void* func_000E5540(void* a, int b);
extern "C" void func_000E4710(void* a);
extern "C" void func_0033D320() {
    int i = 3;
    do {
        if (!D_00872CD8) {
            if (!D_00872C48) {
                TMainTask_Construct(D_00877120);
                func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008869E0);
                D_00872C48 = 1;
            }
            D_00872CD8 = D_00877120;
        }
        void* r = func_000E5540(D_00872CD8, i);
        if (r) func_000E4710(r);
        i++;
    } while (i < 16);
}
