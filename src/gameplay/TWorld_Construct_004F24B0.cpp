#include "common.h"
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void TObject_Construct(void*, void*);
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void TMainTask_Destruct();
extern u8 D_00877120[];
extern u8 D_00898940[];
extern u8 D_0085D1B0[];
extern u8* D_00872824;
extern void* D_00872CD8;
extern s8 D_00872C48;
class CC_CVector_93 { public: char pad[0x7E0]; CC_CVector_93(void* self, void* a, void* b, void* c, void* d); };
extern "C" char* TWorld_Construct(char* self, void* a, void* b, void* c, void* d) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00898940);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 14));
    *(void**)(self + 0x1C) = D_0085D1B0;
    *(void**)self = (void*)D_00872824;
    *(void**)(self + 0x20) = new CC_CVector_93(self, a, b, c, d);
    return self;
}
/* TWorld_Construct was func_004F24B0 (address 0x004F24B0); evidence: analysis/naming/names.csv */
