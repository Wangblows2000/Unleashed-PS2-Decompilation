#include "common.h"
extern "C" char D_00872C48;
extern "C" void* D_00872CD8;
extern "C" char D_00877120[];
extern "C" char D_008977B0[];
extern "C" void func_00422FA0();
extern "C" void TMainTask_Destruct();
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000E55B0(void*);
extern "C" void func_00422F20() {
    func_00422FA0();
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008977B0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E55B0(D_00872CD8);
}
