#include "common.h"
extern "C" f32 D_008709A8;
extern "C" char D_00877120[];
extern "C" char D_008869E0[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872F48;
extern "C" void func_001EC8F0(void* a, f32 f);
extern "C" void func_001EC990(void* a, f32 f);
extern "C" void TMainTask_Construct(void* a);
extern "C" void TMainTask_Destruct(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_000E5140(void* a, f32 f);
extern "C" s8 AdventureScript_Update(void* a, f32 f);
extern "C" int func_0033D630(void* self) {
    func_001EC8F0(D_00872F48, D_008709A8);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008869E0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E5140(D_00872CD8, D_008709A8);
    int r = 0;
    if (AdventureScript_Update(self, D_008709A8) >= 2) r = 2;
    func_001EC990(D_00872F48, D_008709A8);
    return r;
}
