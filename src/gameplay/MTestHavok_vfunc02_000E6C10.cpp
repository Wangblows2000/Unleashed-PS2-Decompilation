#include "common.h"
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_00539F80(void* p, void* q, void* r);
extern "C" void func_000E53B0(void* p);
extern "C" void func_000D2F60(void* p);
extern "C" void func_000D3100(void* p);
extern "C" void func_000D9040(void* p);
extern "C" char D_00877120[];
extern "C" char D_008771D0[];
extern "C" void TMainTask_Destruct();
extern "C" void func_000D2F90();
extern "C" char D_0087C5B8[];
extern "C" char D_0087C5A8[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" void MTestHavok_vfunc02(void* self) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_0087C5B8);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E53B0(D_00872CD8);
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_0087C5A8);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3100(D_00872C64);
    func_000D9040(self);
}
/* MTestHavok_vfunc02 was func_000E6C10 (address 0x000E6C10); evidence: analysis/naming/names.csv */
