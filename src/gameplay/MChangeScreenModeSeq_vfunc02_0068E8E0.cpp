#include "common.h"
class UnkVirt_0068E8E0 { public: char pad[0x1C]; virtual ~UnkVirt_0068E8E0(); };
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_008B4030[];
extern "C" char* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" char D_008771D0[];
extern "C" char D_008B4020[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" void func_000E53B0(void*);
extern "C" void func_000D3100(void*);
extern "C" void func_000D9040(void*);
struct S_0068E8E0 { char pad[0xC]; UnkVirt_0068E8E0* pC; };
extern "C" void MChangeScreenModeSeq_vfunc02(S_0068E8E0* self) {
    if (self->pC) {
        delete self->pC;
        self->pC = 0;
    }
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_008B4030);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E53B0(D_00872CD8);
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_008B4020);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3100(D_00872C64);
    func_000D9040(self);
}
/* MChangeScreenModeSeq_vfunc02 was func_0068E8E0 (address 0x0068E8E0); evidence: analysis/naming/names.csv */
