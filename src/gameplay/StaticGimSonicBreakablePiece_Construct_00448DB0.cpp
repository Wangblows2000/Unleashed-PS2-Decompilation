#include "common.h"
extern "C" char* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00897B50[];
extern "C" u8 D_008595C0[];
extern "C" void TMainTask_Construct(char*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" char* func_000E5540(char*, int);
extern "C" void TObject_Construct(char*, char*);
extern "C" void func_00448ED0(char*);
extern "C" char* StaticGimSonicBreakablePiece_Construct(char* self) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897B50);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 3));
    *(void**)(self + 0x1C) = D_008595C0;
    *(int*)(self + 0x20) = 0;
    func_00448ED0(self);
    return self;
}
/* StaticGimSonicBreakablePiece_Construct was func_00448DB0 (address 0x00448DB0); evidence: analysis/naming/names.csv */
