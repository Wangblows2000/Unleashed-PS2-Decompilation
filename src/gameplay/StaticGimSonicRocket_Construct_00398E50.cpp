#include "common.h"
extern "C" void TMainTask_Construct(void* a);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void* a, void (*b)(), void* c);
extern "C" void* func_000E5540(void* a, int n);
extern "C" void TObject_Construct(void* a, void* b);
extern "C" void func_00398F70(void* a);
extern "C" void* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00890ED0[];
extern "C" u8 D_00856180[];
extern "C" char* StaticGimSonicRocket_Construct(char* self) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00890ED0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 3));
    *(void**)(self + 0x1C) = D_00856180;
    *(int*)(self + 0x20) = 0;
    *(int*)(self + 0x24) = 0;
    func_00398F70(self);
    return self;
}
/* StaticGimSonicRocket_Construct was func_00398E50 (address 0x00398E50); evidence: analysis/naming/names.csv */
