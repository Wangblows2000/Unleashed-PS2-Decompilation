#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const C_0084A2C0&);
extern "C" void TMainTask_Destruct();
extern u8 D_00877120[];
extern u8 D_008989F0[];
extern u8 D_0085D3E0[];
extern u8 D_0085D410[];
extern void* D_00872CD8;
extern s8 D_00872C48;
struct W { int w[15]; };
extern "C" char* GimCommonRestartCollision_Construct(char* self, W* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008989F0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_0085D3E0;
    *(void**)(self + 0x48) = D_0085D410;
    *(W*)(self + 0x170) = *src;
    *(int*)(self + 0x1AC) = 0;
    func_001F80F0(self, func_001F9D00(self + 0xC0));
    return self;
}
/* GimCommonRestartCollision_Construct was func_004F5AC0 (address 0x004F5AC0); evidence: analysis/naming/names.csv */
