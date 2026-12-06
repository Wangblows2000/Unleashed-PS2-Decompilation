#include "common.h"
extern "C" void func_000E1670(void* p);
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_00539F80(void* p, void* q, void* r);
extern "C" void func_000E1A70(void* p, f32 f);
extern "C" void func_000E5140(void* p, f32 f);
extern "C" void func_000E7020(void* p);
extern "C" char D_00874C40[];
extern "C" char D_00877120[];
extern "C" void func_000E16E0();
extern "C" void TMainTask_Destruct();
extern "C" char D_0087C598[];
extern "C" char D_0087C5B8[];
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" f32 D_008709A8;
extern "C" void func_000E6F30(void* self) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_0087C598);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    func_000E1A70(D_00872CC0, D_008709A8);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_0087C5B8);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E5140(D_00872CD8, D_008709A8);
    func_000E7020(self);
}
