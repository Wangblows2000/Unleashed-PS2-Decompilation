#include "common.h"
extern "C" void func_001EC8F0(void*, f32);
extern "C" void func_001EC990(void*, f32);
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000E5140(void*, f32);
extern "C" s8 func_004ADBE0(void*, f32);
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872F48;
extern "C" f32 D_008709A8;
extern "C" u8 D_00877120[];
extern "C" u8 D_008983C0[];
extern "C" int func_004AD950(void* self) {
    func_001EC8F0(D_00872F48, D_008709A8);
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008983C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E5140(D_00872CD8, D_008709A8);
    int r = 0;
    if (func_004ADBE0(self, D_008709A8) >= 2) r = 2;
    func_001EC990(D_00872F48, D_008709A8);
    return r;
}
