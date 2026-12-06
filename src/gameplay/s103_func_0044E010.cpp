#include "common.h"
extern "C" char* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00897C20[];
extern "C" void TMainTask_Construct(char*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" void func_000E55B0(char*);
extern "C" void func_0044E2B0(int);
extern "C" void func_0044E340(int);
extern "C" void func_0044E0C0(char*);
extern "C" void func_0044E370(int);
extern "C" void func_0044E230(char*);
extern "C" void func_0044E010(char* self) {
    func_0044E2B0(*(int*)(self + 4));
    func_0044E340(*(int*)(self + 4));
    func_0044E0C0(self);
    func_0044E370(*(int*)(self + 4));
    func_0044E230(self);
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897C20);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E55B0(D_00872CD8);
}
